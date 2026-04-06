#include QMK_KEYBOARD_H

enum layers {
  L_BASE,
  L_NAV,
  L_NAV_LOCK,
};







/* Tap dance: https://docs.qmk.fm/features/tap_dance */
// Tap dance key names (can be any name). Used in tap_dance_actions and the layers.
enum {
  NAV_TOGGLE_HOLD
};

/* custom function to toggle layer 2: we always want to enable/disable layer 1 with it */
void toggle_layer_2(void) {
  // Check if layer 2 (L_NAV_LOCK) is active by checking the layer state directly
  if (layer_state_is(L_NAV_LOCK)) {
    layer_off(L_NAV);
    layer_off(L_NAV_LOCK);
  } else {
    layer_on(L_NAV);
    layer_on(L_NAV_LOCK);
  }
}

// State for NAV_TOGGLE_HOLD tap dance
static bool nav_layer_activated = false; // Track if we activated the layer

// Finished function for NAV_TOGGLE_HOLD: tap calls toggle_layer_2, hold activates layer 1
void nav_toggle_hold_finished(tap_dance_state_t *state, void *user_data) {
  // If the key is still pressed, it's a hold (even if interrupted)
  if (state->pressed) {
    layer_on(L_NAV);
    nav_layer_activated = true;
  } else {
    // Key was released, it's a tap
    toggle_layer_2();
    nav_layer_activated = false;
  }
}

// Reset function for NAV_TOGGLE_HOLD: deactivate layer 1 if we activated it
void nav_toggle_hold_reset(tap_dance_state_t *state, void *user_data) {
  if (nav_layer_activated) {
    layer_off(L_NAV);
    nav_layer_activated = false;
  }
}

/* list all tap dance keys here */
tap_dance_action_t tap_dance_actions[] = {
  [NAV_TOGGLE_HOLD] = ACTION_TAP_DANCE_FN_ADVANCED(NULL, nav_toggle_hold_finished, nav_toggle_hold_reset)
};
/* end Tap dance */






/* Key overrides: https://docs.qmk.fm/features/key_overrides */
// AltGr + w = <
const key_override_t alt_lower_than = ko_make_basic(MOD_BIT(KC_RIGHT_ALT), KC_Z, KC_NONUS_BACKSLASH);
// AltGr + x = >
const key_override_t alt_greater_than = ko_make_basic(MOD_BIT(KC_RIGHT_ALT), KC_X, LSFT(KC_NONUS_BACKSLASH));
// AltGr + escape = ²
const key_override_t alt_tilde = ko_make_basic(MOD_BIT(KC_RIGHT_ALT), KC_ESCAPE, KC_GRAVE);

const key_override_t *key_overrides[] = {
	&alt_lower_than,
	&alt_greater_than,
	&alt_tilde
};
/* end Key overrides */






/* global qmk function called anytime a key is pressed or released */
bool process_record_user(uint16_t keycode, keyrecord_t *record) {
  // Bootloader mode: go into bootloader if both shift keys are held and KC_EQUAL is pressed
  if (keycode == KC_EQUAL && record->event.pressed) {
    uint8_t mods = get_mods();
    if ((mods & MOD_BIT(KC_LSFT)) && (mods & MOD_BIT(KC_RSFT))) {
      bootloader_jump();
      return false; // Don't process the key further
    }
  }
  return true; // Continue processing other keys normally
}






/* global qmk function called anytime a layer is activated */
layer_state_t layer_state_set_user(layer_state_t state) {
  // send the layer name to the computer on every layer change
  static uint8_t last_highest_layer = 255; // Initialize to invalid value
  uint8_t highest_layer = get_highest_layer(state);

  // Only send if the highest layer actually changed
  if (highest_layer != last_highest_layer) {
    last_highest_layer = highest_layer;
    uint8_t data[32] = {0};
    const char *layer_name;
    switch (highest_layer) {
      case L_BASE:
        layer_name = "base";
        break;
      case L_NAV:
        layer_name = "nav";
        break;
      case L_NAV_LOCK:
        layer_name = "nav-lock";
        break;
      default:
        layer_name = "unknown";
        break;
    }
    for (uint8_t i = 0; i < 31 && layer_name[i] != '\0'; i++) {
      data[i] = layer_name[i];
    }
    host_raw_hid_send(data, 32);
  }
  return state;
}





/* I can either use a 2u left shift or classic 2.25u left shift. Depending on this I build the keymap differently */
#define two_u_shift 1


const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
  [L_BASE] = { \
    { KC_ESCAPE, KC_1, KC_2, KC_3, KC_4, KC_5, KC_6, KC_7, KC_8, KC_9, KC_0, KC_MINUS, KC_EQUAL, KC_BACKSPACE, KC_BACKSPACE}, \
    { KC_TAB, KC_Q, KC_W, KC_E, KC_R, KC_T, KC_Y, KC_U, KC_I, KC_O, KC_P, KC_LEFT_BRACKET, KC_RIGHT_BRACKET, KC_BACKSLASH, KC_NO}, \
    { KC_LCTL, KC_A, KC_S, KC_D, KC_F, KC_G, KC_H, KC_J, KC_K, KC_L, KC_SEMICOLON, KC_QUOTE, KC_NO, KC_ENTER, KC_NO}, \
    { KC_LSFT, KC_NO, KC_Z, KC_X, KC_C, KC_V, KC_B, KC_N, KC_M, KC_COMMA, KC_DOT, KC_SLASH, two_u_shift ? KC_RSFT : KC_NO, two_u_shift ? LGUI(LCTL(LSFT(KC_F15))) : KC_RSFT, LCTL(KC_F15)}, \
    { KC_INSERT, KC_CAPS_LOCK, KC_LALT, KC_NO, LGUI_T(KC_SPACE), KC_NO, KC_NO, TD(NAV_TOGGLE_HOLD), KC_SPACE, KC_NO, KC_RALT, KC_APPLICATION, two_u_shift ? LGUI(LSFT(KC_F15)) : KC_NO, LGUI(KC_F15), KC_F15} \
 },

 /* navigation layer (+ function row) */
 [L_NAV] = { \
    { KC_GRAVE, KC_F1, KC_F2, KC_F3, KC_F4, KC_F5, KC_F6, KC_F7, KC_F8, KC_F9, KC_F10, KC_F11, KC_F12, KC_DELETE, KC_DELETE}, \
    { KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_HOME, KC_PAGE_DOWN, KC_PAGE_UP, KC_END, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS}, \
    { KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_LEFT, KC_DOWN, KC_UP, KC_RIGHT, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS}, \
    { KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_VOLD, KC_VOLU, KC_MUTE, KC_TRNS, KC_UP, KC_RCTL}, \
    { KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_LGUI, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_LEFT, KC_DOWN, KC_RIGHT} \
  },


  /* special layer when we use our toggle tap key to enable nav layer:
  just the escape key and toggle layer keys are set, and we rely on the layer 1 to be active so that the nav works as expected
  (see NAV_TOGGLE_HOLD key implementation) */
  [L_NAV_LOCK] = { \
    { TO(0), KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS}, \
    { KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS}, \
    { KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS}, \
    { KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS}, \
    { KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_LGUI, KC_TRNS, KC_TRNS, TO(0), KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS} \
  }
};
