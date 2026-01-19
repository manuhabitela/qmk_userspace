#include QMK_KEYBOARD_H
#include "utils.c"

enum layers {
  L_BASE,
  L_NAV_HOLD,
  L_NAV_TAP,
};

/* Tap dance: https://docs.qmk.fm/features/tap_dance */
// Tap dance key names (can be any name). Used in tap_dance_actions and the layers.
enum {
  MO_INSERT
};

/* custom function to toggle layer 2: we always want to enable/disable layer 1 with it */
void toggle_layer_2(void) {
  if (layer_state_is(2)) {
    layer_off(1);
    layer_off(2);
  } else {
    layer_on(1);
    layer_on(2);
  }
}

/* list all tap dance keys here. Can be described easily with the CUSTOM_TAP_DANCE helper (see utils.c) */
tap_dance_action_t tap_dance_actions[] = {
  [MO_INSERT] = CUSTOM_TAP_DANCE(
    .tap_callback = toggle_layer_2,
    .single_hold_keycode = KC_INSERT
  )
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






/* Chordal hold tuning (note: disabled for now to try our chordal layout below) */
/* we have chordal hold enabled for homerow mods, but we don't want it enabled for our thumb gui mod tap */
// bool get_chordal_hold(uint16_t tap_hold_keycode, keyrecord_t* tap_hold_record, uint16_t other_keycode, keyrecord_t* other_record) {
//   if (tap_hold_keycode == LGUI_T(KC_SPACE)) {
//     return true;
//   }
//   return get_chordal_hold_default(tap_hold_record, other_record);
// }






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






const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
  [L_BASE] = LAYOUT_60_ansi_split_space_rshift(
    KC_ESCAPE, KC_1, KC_2, KC_3, KC_4, KC_5, KC_6, KC_7, KC_8, KC_9, KC_0, KC_MINUS, KC_EQUAL, KC_BACKSPACE,
    KC_TAB, KC_Q, KC_W, KC_E, KC_R, KC_T, KC_Y, KC_U, KC_I, KC_O, KC_P, KC_LEFT_BRACKET, KC_RIGHT_BRACKET, KC_BACKSLASH,
    KC_LCTL, KC_A, KC_S, KC_D, KC_F, KC_G, KC_H, KC_J, KC_K, KC_L, KC_SEMICOLON, KC_QUOTE, KC_ENTER,
    KC_LSFT, KC_Z, KC_X, KC_C, KC_V, KC_B, KC_N, KC_M, KC_COMMA, KC_DOT, KC_SLASH, KC_RSFT, KC_CAPS_LOCK,
    TD(MO_INSERT), LCTL(KC_F15), KC_LALT, LGUI_T(KC_SPACE), MO(1), KC_SPACE, KC_RALT, KC_APPLICATION, LGUI(KC_F15), KC_F15
  ),

  /* navigation layer (+ function row) */
  [L_NAV_HOLD] = LAYOUT_60_ansi_split_space_rshift(
    KC_GRAVE, KC_F1, KC_F2, KC_F3, KC_F4, KC_F5, KC_F6, KC_F7, KC_F8, KC_F9, KC_F10, KC_F11, KC_F12, KC_DELETE,
    KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_HOME, KC_PAGE_DOWN, KC_PAGE_UP, KC_END, KC_TRNS, KC_TRNS, KC_TRNS,
    KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_LEFT, KC_DOWN, KC_UP, KC_RIGHT, KC_TRNS, KC_TRNS,
    KC_TRNS, QK_AUTO_SHIFT_TOGGLE, QK_AUTO_SHIFT_DOWN, QK_AUTO_SHIFT_UP, QK_AUTO_SHIFT_REPORT, KC_TRNS, KC_TRNS, LUMBERJ, KC_VOLD, KC_VOLU, KC_MUTE, KC_TRNS, KC_TRNS,
    KC_TRNS, KC_TRNS, KC_TRNS, KC_LGUI, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_RCTL
  ),

  /* special layer when we use our toggle tap key to enable nav layer:
  just the escape key is set, and we rely on the layer 1 to be active so that the nav works as expected
  (see MO_INSERT key implementation) */
  [L_NAV_TAP] = LAYOUT_60_ansi_split_space_rshift(
    TO(0), KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
    KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
    KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
    KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
    KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_NO, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS
  )
};

// const char chordal_hold_layout[MATRIX_ROWS][MATRIX_COLS] PROGMEM = LAYOUT_60_ansi_split_space_rshift(
//   '*', 'L', 'L', 'L', 'L', 'L', 'L', 'R', 'R', 'R', 'R', 'R', 'R', 'R',
//   '*', 'L', 'L', 'L', 'L', 'L', 'R', 'R', 'R', 'R', 'R', 'R', 'R', 'R',
//   '*', 'L', 'L', 'L', 'L', 'L', 'R', 'R', 'R', 'R', 'R', 'R', 'R',
//   '*', 'L', 'L', 'L', 'L', 'L', 'R', 'R', 'R', 'R', 'R', '*', 'R',
//   '*', '*', '*', '*', '*', '*', '*', '*', '*', '*'
// );
