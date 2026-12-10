#include QMK_KEYBOARD_H

#define X_NA KC_NO // present but not available for use
#define X_NU KC_NO // available but not used

enum layers { BASE, GAME, COLE, MEDR, NAVR, MOUR, NSSL, NSL, FUNL };

// Left-hand home row mods
#define MODS_A LGUI_T(KC_A)
#define MODS_S LALT_T(KC_S)
#define MODS_CM_R LALT_T(KC_R)
#define MODS_D LCTL_T(KC_D)
#define MODS_CM_S LCTL_T(KC_S)
#define MODS_F LSFT_T(KC_F)
#define MODS_CM_T LSFT_T(KC_T)
#define MODS_G HYPR_T(KC_G)
#define MODS_X ALGR_T(KC_X)

// Right-hand home row mods
#define MODS_H HYPR_T(KC_H)
#define MODS_CM_M HYPR_T(KC_M)
#define MODS_J RSFT_T(KC_J)
#define MODS_CM_N RSFT_T(KC_N)
#define MODS_K RCTL_T(KC_K)
#define MODS_CM_E RCTL_T(KC_E)
#define MODS_L LALT_T(KC_L)
#define MODS_CM_I LALT_T(KC_I)
#define MODS_SCLN LGUI_T(KC_SCLN)
#define MODS_CM_O LGUI_T(KC_O)
#define MODS_DOT ALGR_T(KC_DOT)

#define CAPSLOCK LSFT(KC_CAPS)

enum combos {
  CMB_CAPS,
  CMB_MINUS,
  CMB_UNDER,
  CMB_EQUAL,
};

const uint16_t PROGMEM caps_combo[] = {MODS_F, MODS_J, COMBO_END};
const uint16_t PROGMEM minus_combo[] = {KC_B, MODS_H, COMBO_END};
const uint16_t PROGMEM under_combo[] = {KC_B, KC_N, COMBO_END};
const uint16_t PROGMEM equal_combo[] = {KC_B, KC_Y, COMBO_END};

combo_t key_combos[] = {
  // [CMB_CAPS] = COMBO(caps_combo, LSFT(KC_CAPS)),
  [CMB_CAPS]  = COMBO_ACTION(caps_combo),
  [CMB_MINUS] = COMBO_ACTION(minus_combo),
  [CMB_UNDER] = COMBO_ACTION(under_combo),
  [CMB_EQUAL] = COMBO_ACTION(equal_combo),
};

// The symbol combos must start with B, so fast rolls like "nb" (N pressed
// before B) don't trigger them.
bool get_combo_must_press_in_order(uint16_t combo_index, combo_t *combo) {
  switch (combo_index) {
    case CMB_MINUS:
    case CMB_UNDER:
    case CMB_EQUAL:
      return true;
    default:
      return false;
  }
}

// Tighter window for the symbol combos so cross-hand rolls
// ("by", "bh", "bn") are less likely to be read as a chord.
uint16_t get_combo_term(uint16_t combo_index, combo_t *combo) {
  switch (combo_index) {
    case CMB_MINUS:
    case CMB_UNDER:
    case CMB_EQUAL:
      return 50;
    default:
      return COMBO_TERM;
  }
}

void process_combo_event(uint16_t combo_index, bool pressed) {
  switch(combo_index) {
    case CMB_CAPS:
      if (pressed) {
          caps_word_on();
      }
      break;
    case CMB_MINUS:
      if (pressed) {
          SEND_STRING("-");
      }
      break;
    case CMB_UNDER:
      if (pressed) {
          SEND_STRING("_");
      }
      break;
    case CMB_EQUAL:
      if (pressed) {
          SEND_STRING("=");
      }
      break;
  }
}

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
  [BASE] = LAYOUT(
    KC_MINS,  KC_W,     KC_E,      KC_R,    KC_T,                                                      KC_Y,   KC_U,    KC_I,     KC_O,      KC_QUOT,
    KC_Q,     MODS_S,   MODS_D,    MODS_F,  MODS_G,                                                    MODS_H, MODS_J,  MODS_K,   MODS_L,    KC_P,
    MODS_A,   MODS_X,   KC_C,      KC_V,    KC_B,     KC_TILDE,                             TO(GAME),  KC_N,   KC_M,    KC_COMM,  MODS_DOT,  MODS_SCLN,
    KC_Z,     KC_LEFT,  KC_RIGHT,  LT(MEDR, KC_TAB),  LT(NAVR, KC_SPC),  LT(MOUR, KC_ESC),
                                                                LT(NSSL, KC_ENT),  LT(NSL, KC_BSPC),  LT(FUNL, KC_DEL), KC_DOWN,  KC_UP,     KC_SLSH
  ),
  [GAME] = LAYOUT(
    KC_MINS,  KC_Q,  KC_W,  KC_E,   KC_R,                               KC_Y,    KC_U,      KC_I,     KC_O,    KC_QUOT,
    KC_LSFT,  KC_A,  KC_S,  KC_D,   KC_F,                               KC_H,    KC_J,      KC_K ,    KC_L,    KC_P,
    KC_LCTL,  KC_Z,  KC_X,  KC_C,   KC_V,  CAPSLOCK,         TO(COLE),  KC_N,    KC_M,      KC_COMM,  KC_DOT,  KC_SCLN,
    KC_LALT,  KC_LEFT, KC_RIGHT, LT(FUNL, KC_TAB), KC_SPC, LT(NSL, KC_ESC),
                                                   KC_ENT, LT(NSL, KC_BSPC), LT(FUNL, KC_DEL), KC_DOWN, KC_UP, KC_SLSH
  ),
  [COLE] = LAYOUT(
    KC_MINS,  KC_W,       KC_F,       KC_P,       KC_B,                                                      KC_J,      KC_L,      KC_U,      KC_Y,      KC_QUOT,
    KC_Q,     MODS_CM_R,  MODS_CM_S,  MODS_CM_T,  MODS_G,                                                    MODS_CM_M, MODS_CM_N, MODS_CM_E, MODS_CM_I, KC_SCLN,
    MODS_A,   MODS_X,     KC_C,       KC_D,       KC_V,     KC_TILDE,                             TO(BASE),  KC_K,      KC_H,      KC_COMM,   MODS_DOT,  MODS_CM_O,
    KC_Z,     KC_LEFT,    KC_RIGHT,   LT(MEDR,    KC_TAB),  LT(NAVR, KC_SPC),  LT(MOUR, KC_ESC),
                                                                LT(NSSL, KC_ENT),  LT(NSL, KC_BSPC),  LT(FUNL, KC_DEL), KC_DOWN,  KC_UP,     KC_SLSH
  ),
  [NAVR] = LAYOUT(
    X_NA,    X_NA,    X_NA,    X_NA,    X_NA,                                 X_NA,    X_NA,    X_NA,    X_NA,      X_NA,
    X_NA,    OSM(MOD_LALT), OSM(MOD_LCTL), OSM(MOD_LSFT), X_NA,               KC_LEFT, KC_DOWN, KC_UP,   KC_RGHT,   KC_CAPS,
    OSM(MOD_LGUI), OSM(MOD_RALT), X_NA,    X_NA,    X_NA,    X_NA,   X_NA,    KC_HOME, KC_PGDN, KC_PGUP, KC_END,    KC_INS,
    X_NA,    X_NA,    X_NA,    X_NA,    X_NA,    X_NA,   KC_ENT,  KC_BSPC, KC_DEL,  X_NA,    X_NA,    X_NA
  ),
  [MOUR] = LAYOUT(
    X_NA,    X_NA,    X_NA,    X_NA,    X_NA,                     X_NA,    MS_WHLL, MS_BTN1, MS_WHLR, X_NA,
    X_NA,    KC_LALT, KC_LCTL, KC_LSFT, X_NA,                     X_NA,    MS_LEFT, MS_UP, MS_RGHT, X_NA,
    KC_LGUI, KC_ALGR, X_NA,    X_NA,    X_NA,    X_NA,   X_NA,    X_NA,    MS_WHLD, MS_DOWN, MS_WHLU, X_NA,
    X_NA,    X_NA,    X_NA,    X_NA,    X_NA,    X_NA,   MS_BTN1, MS_BTN3, MS_BTN2, X_NA,    X_NA,    X_NA
  ),
  [MEDR] = LAYOUT(
    X_NA,    X_NA,    X_NA,    X_NA,    X_NA,                     X_NA,    X_NA,    X_NA,    X_NA,    X_NA,
    KC_LGUI, KC_LALT, KC_LCTL, KC_LSFT, X_NA,                     KC_MPRV, KC_VOLD, KC_VOLU, KC_MNXT, X_NA,
    X_NA,    KC_ALGR, X_NA,    X_NA,    X_NA,    X_NA,   X_NA,    X_NA,    X_NA,    X_NA,    X_NA,    X_NA,
    X_NA,    X_NA,    X_NA,    X_NA,    X_NA,    X_NA,   KC_MSTP, KC_MPLY, KC_MUTE, LGUI(KC_DOWN),    LGUI(KC_UP),    X_NA
  ),
  [FUNL] = LAYOUT(
    KC_F12,  KC_F7,   KC_F8,   KC_F9,   KC_PSCR,                  KC_PSCR,  X_NA,    X_NA,    X_NA,    X_NA,
    KC_F11,  KC_F4,   KC_F5,   KC_F6,   KC_SCRL,                  KC_SCRL,  KC_LSFT, KC_LCTL, KC_LALT, X_NA,
    KC_F10,  KC_F1,   KC_F2,   KC_F3,   KC_PAUS,  X_NA,  X_NA,    KC_PAUS,  X_NA,    X_NA,    KC_ALGR, LGUI_T(KC_INS),
    CAPSLOCK, LGUI(KC_LEFT), LGUI(KC_RIGHT), KC_TAB,  KC_SPC,  KC_ESC, X_NA,   X_NA,    X_NA,    X_NA,    X_NA,    X_NA
  ),
  // Numbers + number symbols
  [NSL] = LAYOUT(
    KC_MINS, KC_7,    KC_8,    KC_9,    KC_PSLS,                  X_NA,    X_NA,    X_NA,    X_NA,    KC_QUOT,
    KC_PLUS, KC_4,    KC_5,    KC_6,    KC_ASTR,                  X_NA,    KC_LSFT, KC_LCTL, KC_LALT, X_NA,
    KC_0,    KC_1,    KC_2,    KC_3,    KC_PIPE, KC_COMM,  X_NA,  X_NA,    X_NA,    X_NA,    KC_ALGR, KC_LGUI,
    KC_COLN, KC_LT,   KC_GT,   KC_EQL,  KC_SPC,  KC_DOT,   X_NA,  X_NA,    X_NA,    X_NA,    X_NA,    X_NA
  ),
  // Special characters
  [NSSL] = LAYOUT(
    KC_EXLM, KC_AT,   KC_LBRC, KC_RBRC, KC_SLSH,                  X_NA,    X_NA,    X_NA,    X_NA,    KC_QUOT,
    KC_HASH, KC_DLR,  KC_LPRN, KC_RPRN, KC_ASTR,                  KC_AMPR, KC_LSFT, KC_LCTL, KC_LALT, X_NA,
    KC_PERC, KC_CIRC, KC_LCBR, KC_RCBR, KC_BSLS, KC_TILDE, X_NA,  KC_PIPE, X_NA,    X_NA,    KC_ALGR, LGUI_T(KC_COLN),
    KC_GRV,  KC_LT,   KC_GT,   KC_EQL,  KC_SPC,  KC_SCLN, X_NA,   X_NA,    X_NA,    X_NA,    X_NA,    KC_SLSH
  )
};
