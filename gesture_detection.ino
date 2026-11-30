// ============================================================
// 5-FINGER GESTURE SYSTEM
//   29 STATIC GESTURES  (3 removed from the original 32)
//   5  DYNAMIC GESTURES (finger wiggles)
//
// RECOGNITION RULES
//   * Static : the same pose must be HELD for STATIC_HOLD_MS.
//   * Dynamic: any pose change cancels the pending static timer;
//              the sequence must finish within DYN_WINDOW_MS.
//   * After a dynamic gesture, the current pose is silenced until
//     it changes, and there is a short COOLDOWN_MS.
// ============================================================


// -------------------- PIN DEFINITIONS --------------------

const int indexPin  = A0;
const int middlePin = A1;
const int ringPin   = A2;
const int littlePin = A3;
const int thumbPin  = A4;


// -------------------- THRESHOLDS --------------------
const int INDEX_THRESHOLD = 30;
const int MIDDLE_THRESHOLD = 67;
const int RING_THRESHOLD = 112;
const int LITTLE_THRESHOLD = 104;
const int THUMB_THRESHOLD = 20;  

const int HYST_INDEX  = 8;
const int HYST_MIDDLE = 4;
const int HYST_RING   = 12;
const int HYST_LITTLE = 10;
const int HYST_THUMB  = 60;


// -------------------- TIMING (tune these) --------------------

const unsigned long SAMPLE_MS      = 10;    // sensor read interval
const unsigned long DEBOUNCE_MS    = 40;    // pose must be steady this long
const unsigned long STATIC_HOLD_MS = 500;   // hold time for static gestures
const unsigned long DYN_WINDOW_MS  = 2000;  // max time for S-B-S-B-S
const unsigned long COOLDOWN_MS    = 500;   // pause after a dynamic gesture

#define DEBUG_MASK 0   // 1 = print sensor values on every pose change


// -------------------- FINGER BITS --------------------

const uint8_t THUMB_BIT  = 0b10000;
const uint8_t INDEX_BIT  = 0b01000;
const uint8_t MIDDLE_BIT = 0b00100;
const uint8_t RING_BIT   = 0b00010;
const uint8_t LITTLE_BIT = 0b00001;
const uint8_t ALL_BITS   = 0b11111;

// Finger groups for the 5 dynamic gestures (D1..D5)
const uint8_t DYN_COUNT = 5;
const uint8_t dynGroup[DYN_COUNT] = {
  INDEX_BIT,                              // D1
  THUMB_BIT,                              // D2
  INDEX_BIT | MIDDLE_BIT,                 // D3
  INDEX_BIT | MIDDLE_BIT | RING_BIT,      // D4
  ALL_BITS                                // D5
};


// -------------------- STATE --------------------

int rawIndex, rawMiddle, rawRing, rawLittle, rawThumb;

uint8_t candidateMask = 0;          // latest raw reading
unsigned long candidateSince = 0;
uint8_t stableMask = 0;             // debounced pose
unsigned long maskSince = 0;        // when stable pose began
bool staticFired = false;           // static already handled for this pose
unsigned long cooldownUntil = 0;
unsigned long lastSample = 0;

// History of stable poses (newest last)
struct HistEntry {
  uint8_t mask;
  unsigned long t;
};
const uint8_t HIST_N = 24;
HistEntry hist[HIST_N];
uint8_t histHead = 0;    // next write position
uint8_t histCount = 0;


// ============================================================
// STATIC GESTURE TABLE   (returns NULL if unassigned)
// ============================================================

const __FlashStringHelper* staticAction(uint8_t code) {
  switch (code) {
    case 0:  return F("I need help.");       // G1
    case 1:  return NULL;                    // G2  REMOVED
    case 2:  return F("I am hungry.");       // G3
    case 3:  return F("I am thirsty.");      // G4
    case 4:  return NULL;                    // G5  REMOVED
    case 5:  return F("No.");                // G6
    case 6:  return F("Please wait.");       // G7
    case 7:  return F("Please stop.");       // G8
    case 8:  return F("Come here.");         // G9
    case 9:  return F("Go there.");          // G10
    case 10: return F("Call someone.");      // G11
    case 11: return F("I am tired.");        // G12
    case 12: return F("Thank you.");         // G13
    case 13: return F("Sorry.");             // G14
    case 14: return F("I am okay.");         // G15
    case 15: return F("I need assistance."); // G16
    case 16: return F("Hello.");             // G17
    case 17: return F("Goodbye.");           // G18
    case 18: return F("I am cold.");         // G19
    case 19: return F("I am hot.");          // G20
    case 20: return NULL;                    // G21 REMOVED
    case 21: return F("I need medicine.");   // G22
    case 22: return F("I need to sit.");     // G23
    case 23: return F("I need to stand.");   // G24
    case 24: return F("Please come.");       // G25
    case 25: return F("Please go.");         // G26
    case 26: return F("Turn left.");         // G27
    case 27: return F("Turn right.");        // G28
    case 28: return F("Move forward.");      // G29
    case 29: return F("Move backward.");     // G30
    case 30: return F("Stop.");              // G31
  }
  return NULL;
}

const __FlashStringHelper* dynAction(uint8_t d) {
  switch (d) {
    case 0: return F("Yes.");          // D1
    case 1: return F("No.");           // D2
    case 2: return F("Come here.");    // D3
    case 3: return F("Stop.");         // D4
    case 4: return F("Emergency!");    // D5
  }
  return NULL;
}


// ============================================================
// HELPERS
// ============================================================

uint8_t lastRawMask = 0;

uint8_t applyHyst(uint8_t m, uint8_t bit, int value, int thr, int hyst) {
  if (value > thr + hyst)      m |= bit;     // clearly straight
  else if (value < thr - hyst) m &= ~bit;    // clearly bent
  return m;                                  // in between: keep previous
}

// The Uno has one ADC shared by all pins. A throwaway read first lets the
// ADC settle on the new pin so a neighbouring finger doesn't bleed in.
int readPin(int pin) {
  analogRead(pin);
  delayMicroseconds(200);
  return analogRead(pin);
}

uint8_t readMask() {
  rawIndex  = readPin(indexPin);
  rawMiddle = readPin(middlePin);
  rawRing   = readPin(ringPin);
  rawLittle = readPin(littlePin);
  rawThumb  = readPin(thumbPin);

  uint8_t m = lastRawMask;
  m = applyHyst(m, THUMB_BIT,  rawThumb,  THUMB_THRESHOLD,  HYST_THUMB);
  m = applyHyst(m, INDEX_BIT,  rawIndex,  INDEX_THRESHOLD,  HYST_INDEX);
  m = applyHyst(m, MIDDLE_BIT, rawMiddle, MIDDLE_THRESHOLD, HYST_MIDDLE);
  m = applyHyst(m, RING_BIT,   rawRing,   RING_THRESHOLD,   HYST_RING);
  m = applyHyst(m, LITTLE_BIT, rawLittle, LITTLE_THRESHOLD, HYST_LITTLE);
  lastRawMask = m;
  return m;
}

void printMask(uint8_t m) {
  for (int b = 4; b >= 0; b--) {
    Serial.print((m >> b) & 1);
    if (b > 0) Serial.print(' ');
  }
}

void pushHistory(uint8_t mask, unsigned long t) {
  hist[histHead].mask = mask;
  hist[histHead].t = t;
  histHead = (histHead + 1) % HIST_N;
  if (histCount < HIST_N) histCount++;
}

// i = 0 -> newest entry
HistEntry& histAt(uint8_t i) {
  return hist[(histHead + HIST_N - 1 - i) % HIST_N];
}


// ============================================================
// DYNAMIC DETECTION
// Looks backwards through recent poses for S-B-S-B-S of `group`
// (S = every finger in group straight, B = every finger bent),
// with all fingers outside the group unchanged. In-between
// "half-moved" poses are tolerated.
// ============================================================

bool matchDynamic(uint8_t group, unsigned long now) {
  if (histCount < 5) return false;

  uint8_t others = histAt(0).mask & (~group) & ALL_BITS;
  bool wantStraight = true;       // newest phase must be S
  uint8_t phases = 0;
  unsigned long tP1 = 0;          // time of the first bend

  for (uint8_t i = 0; i < histCount && phases < 5; i++) {
    HistEntry &e = histAt(i);

    if ((e.mask & (~group) & ALL_BITS) != others) return false;  // other finger moved

    uint8_t g = e.mask & group;
    bool pureS = (g == group);
    bool pureB = (g == 0);

    if (i == 0 && !pureS) return false;      // must end on S
    if (!pureS && !pureB) continue;          // half-moved, skip

    if (pureS == wantStraight) {
      phases++;
      wantStraight = !wantStraight;
      if (phases == 4) tP1 = e.t;
    }
  }
  return (phases == 5) && ((now - tP1) <= DYN_WINDOW_MS);
}

void fireDynamic(uint8_t d, unsigned long now) {
  Serial.print(F("SMS:"));
  Serial.println(dynAction(d));

  histCount = 0;
  histHead = 0;
  pushHistory(stableMask, now);
  cooldownUntil = now + COOLDOWN_MS;
  staticFired = true;
}

void checkDynamic(unsigned long now) {
  for (uint8_t d = 0; d < DYN_COUNT; d++) {
    if (matchDynamic(dynGroup[d], now)) {
      fireDynamic(d, now);
      return;
    }
  }
}

void fireStatic(uint8_t code) {
  const __FlashStringHelper* a = staticAction(code);
  if (a == NULL) return;

  Serial.print(F("SMS:"));
  Serial.println(a);
}


// ============================================================
// SETUP
// ============================================================

void setup() {
  Serial.begin(9600);

  unsigned long now = millis();
  uint8_t m = readMask();
  candidateMask = stableMask = m;
  candidateSince = maskSince = now;
  pushHistory(m, now);
  staticFired = false;

  Serial.println(F("Gesture system ready."));
}


// ============================================================
// LOOP  (non-blocking)
// ============================================================

void loop() {
  unsigned long now = millis();
  if (now - lastSample < SAMPLE_MS) return;
  lastSample = now;

  // ---- read + debounce ----
  uint8_t raw = readMask();
  if (raw != candidateMask) {
    candidateMask = raw;
    candidateSince = now;
  }

  // ---- pose changed (and steady) ----
  if (candidateMask != stableMask && (now - candidateSince) >= DEBOUNCE_MS) {
    stableMask = candidateMask;
    maskSince = candidateSince;
    staticFired = false;                 // new pose: cancel pending static
    pushHistory(stableMask, candidateSince);

#if DEBUG_MASK
    Serial.print(F("Pose: "));
    printMask(stableMask);
    Serial.print(F("  | I:")); Serial.print(rawIndex);
    Serial.print(F(" M:"));     Serial.print(rawMiddle);
    Serial.print(F(" R:"));     Serial.print(rawRing);
    Serial.print(F(" L:"));     Serial.print(rawLittle);
    Serial.print(F(" T:"));     Serial.println(rawThumb);
#endif

    if (now >= cooldownUntil) checkDynamic(now);
  }

  // ---- static gesture: held long enough ----
  if (!staticFired && now >= cooldownUntil && (now - maskSince) >= STATIC_HOLD_MS) {
    staticFired = true;
    fireStatic(stableMask);
  }
}
