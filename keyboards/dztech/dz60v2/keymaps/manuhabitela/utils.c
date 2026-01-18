#include QMK_KEYBOARD_H

/* Tap dance related code: https://docs.qmk.fm/features/tap_dance */
typedef enum {
  TD_NONE,
  TD_UNKNOWN,
  TD_SINGLE_TAP,
  TD_SINGLE_HOLD,
  TD_DOUBLE_TAP,
  TD_DOUBLE_HOLD,
  TD_DOUBLE_SINGLE_TAP
} td_state_t;

typedef struct {
  bool is_press_action;
  td_state_t state;
} td_tap_t;

td_state_t cur_dance(tap_dance_state_t *state) {
  if (state->count == 1) {
    if (state->interrupted || !state->pressed) return TD_SINGLE_TAP;
    // Key has not been interrupted, but the key is still held. Means you want to send a 'HOLD'.
    else return TD_SINGLE_HOLD;
  } else if (state->count == 2) {
    // TD_DOUBLE_SINGLE_TAP is to distinguish between typing "pepper", and actually wanting a double tap
    // action when hitting 'pp'. Suggested use case for this return value is when you want to send two
    // keystrokes of the key, and not the 'double tap' action/macro.
    if (state->interrupted) return TD_DOUBLE_SINGLE_TAP;
    else if (state->pressed) return TD_DOUBLE_HOLD;
    else return TD_DOUBLE_TAP;
  } else return TD_UNKNOWN;
}

/*
 * CUSTOM_TAP_DANCE helper code to easily define tap dance keys
 *
 * (I'm sure this is a bit convoluted, it's made with AI, I just don't know how to code in C)
 *
 * Usage example (press space on tap, hold shift on hold):
 *
 *   enum {
 *     MY_TAP_DANCE
 *   };
 *
 *   tap_dance_action_t tap_dance_actions[] = {
 *     [MY_TAP_DANCE] = CUSTOM_TAP_DANCE(
 *       .tap_keycode = KC_SPACE,
 *       .single_hold_keycode = KC_LSHIFT
 *     )
 *   };
 *
 * Or with a custom callback function on tap:
 *
 *   void my_tap_function(void) {
 *     // your code here, for example layout-related stuff
 *   }
 *
 *   tap_dance_action_t tap_dance_actions[] = {
 *     [MY_TAP_DANCE] = CUSTOM_TAP_DANCE(
 *       .tap_keycode = 0, // this must be set to 0 to use a callback function
 *       .tap_callback = my_tap_function,
 *       .single_hold_keycode = KC_LSHIFT
 *     )
 *   };
 */
// Configuration structure for custom tap dance
typedef struct {
  // Tap action: if tap_keycode is 0, use tap_callback; otherwise use tap_keycode
  uint16_t tap_keycode;
  void (*tap_callback)(void);

  // Single hold action: if single_hold_keycode is 0, use single_hold_callback; otherwise use keycode
  uint16_t single_hold_keycode;
  void (*single_hold_callback)(void);

  // Double tap action (optional)
  uint16_t double_tap_keycode;
  void (*double_tap_callback)(void);

  // Double hold action (optional)
  uint16_t double_hold_keycode;
  void (*double_hold_callback)(void);
} custom_tap_dance_config_t;

// State storage for custom tap dance
typedef struct {
  td_state_t state;
  uint16_t held_keycode;  // Track which keycode is currently held (for reset)
} custom_tap_dance_state_t;

// Global state storage indexed by tap dance index
#define MAX_CUSTOM_TD 16
static custom_tap_dance_state_t custom_td_states[MAX_CUSTOM_TD] = {{0}};

// Generic finished function for custom tap dance
// Uses tap_dance_state_t->index to find the config in user_data
void custom_tap_dance_finished(tap_dance_state_t *state, void *user_data) {
  custom_tap_dance_config_t *config = (custom_tap_dance_config_t *)user_data;
  uint8_t idx = state->index;
  if (idx >= MAX_CUSTOM_TD) return;

  custom_tap_dance_state_t *td_state = &custom_td_states[idx];

  // Get current dance state using cur_dance helper
  td_state_t dance_state = cur_dance(state);
  td_state->state = dance_state;

  switch (dance_state) {
    case TD_SINGLE_TAP:
      if (config->tap_keycode) {
        tap_code(config->tap_keycode);
      } else if (config->tap_callback) {
        config->tap_callback();
      }
      break;

    case TD_SINGLE_HOLD:
      if (config->single_hold_keycode) {
        register_code(config->single_hold_keycode);
        td_state->held_keycode = config->single_hold_keycode;
      } else if (config->single_hold_callback) {
        config->single_hold_callback();
        td_state->held_keycode = 0;
      }
      break;

    case TD_DOUBLE_TAP:
      if (config->double_tap_keycode) {
        tap_code(config->double_tap_keycode);
      } else if (config->double_tap_callback) {
        config->double_tap_callback();
      }
      break;

    case TD_DOUBLE_HOLD:
      if (config->double_hold_keycode) {
        register_code(config->double_hold_keycode);
        td_state->held_keycode = config->double_hold_keycode;
      } else if (config->double_hold_callback) {
        config->double_hold_callback();
        td_state->held_keycode = 0;
      }
      break;

    default:
      break;
  }
}

// Generic reset function for tap dances
void custom_tap_dance_reset(tap_dance_state_t *state, void *user_data) {
  uint8_t idx = state->index;
  if (idx >= MAX_CUSTOM_TD) return;

  custom_tap_dance_state_t *td_state = &custom_td_states[idx];

  // Unregister any held keycode
  if (td_state->held_keycode) {
    unregister_code(td_state->held_keycode);
    td_state->held_keycode = 0;
  }

  td_state->state = TD_NONE;
}

// Macro to create tap dance action
// Usage: CUSTOM_TAP_DANCE(.tap_keycode = KC_X, .single_hold_keycode = KC_Y)
// Or: CUSTOM_TAP_DANCE(.tap_callback = my_func, .single_hold_keycode = KC_INSERT)
#define CUSTOM_TAP_DANCE(...) \
  { \
    .fn = {NULL, custom_tap_dance_finished, custom_tap_dance_reset}, \
    .user_data = &((custom_tap_dance_config_t){__VA_ARGS__}), \
  }
/* end Tap dance related code */
