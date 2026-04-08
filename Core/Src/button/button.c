#include "button/button.h"
#include <string.h>

static const struct button_config_t default_config = { .debounce_press_ms = 20,
		.debounce_release_ms = 20, .hold_threshold_ms = 800 };

static void fire_callback(struct button_t *btn, enum button_state_t state) {
	if (state < BTN_STATE_LEN && btn->callbacks[state] != NULL) {
		btn->callbacks[state](btn->user_data);
	}
}

static void enter_state(struct button_t *btn, enum button_state_t new_state) {
	btn->previous_state = btn->current_state;
	btn->current_state = new_state;
	btn->state_enter_tick = btn->get_ticks_ms();
	btn->debounce_start_tick = 0; // reset on transition

	if (new_state == BTN_STATE_IDLE || new_state == BTN_STATE_PRESSED) {
		btn->hold_fired = 0;
	}

	fire_callback(btn, new_state);
}

static void enter_state_silent(struct button_t *btn,
		enum button_state_t new_state) {
	btn->previous_state = btn->current_state;
	btn->current_state = new_state;
	btn->state_enter_tick = btn->get_ticks_ms();
	btn->debounce_start_tick = 0; // reset on transition
}

void button_init(struct button_t *btn, uint8_t (*read_pin)(void),
		uint32_t (*get_ticks_ms)(void), const struct button_config_t *config,
		void *user_data) {

	memset(btn, 0, sizeof(struct button_t));

	btn->read_pin = read_pin;
	btn->get_ticks_ms = get_ticks_ms;
	btn->config = (config != NULL) ? *config : default_config;
	btn->user_data = user_data;

	btn->previous_state = BTN_STATE_IDLE;
	btn->current_state = BTN_STATE_IDLE;
}

void button_register(struct button_t *btn, enum button_state_t state,
		button_callback_t callback) {
	if (btn != NULL && state < BTN_STATE_LEN) {
		btn->callbacks[state] = callback;
	}
}

void button_update(struct button_t *btn) {
	uint8_t raw = btn->read_pin();
	uint32_t now = btn->get_ticks_ms();

	switch (btn->current_state) {
	case BTN_STATE_IDLE:
		if (raw) {
			if (btn->debounce_start_tick == 0) {
				// first reading
				btn->debounce_start_tick = now;
			} else if ((now - btn->debounce_start_tick)
					>= btn->config.debounce_press_ms) {
				// pin high long enough
				btn->hold_fired = 0;
				enter_state(btn, BTN_STATE_PRESSED);
			}
		} else {
			// pin released
			btn->debounce_start_tick = 0;
		}
		break;

	case BTN_STATE_PRESSED:
		if (raw) {
			// still holding
			btn->debounce_start_tick = 0;

			// are we holding long enough?
			if (!btn->hold_fired
					&& (now - btn->state_enter_tick)
							>= btn->config.hold_threshold_ms) {
				btn->hold_fired = 1;
				enter_state(btn, BTN_STATE_HOLD);
			}
		} else {
			// release debounce window
			if (btn->debounce_start_tick == 0) {
				btn->debounce_start_tick = now;
			} else if ((now - btn->debounce_start_tick)
					>= btn->config.debounce_release_ms) {
				enter_state(btn, BTN_STATE_RELEASED);
			}
		}
		break;

	case BTN_STATE_HOLD:
		if (!raw) {
			if (btn->debounce_start_tick == 0) {
				btn->debounce_start_tick = now;
			} else if ((now - btn->debounce_start_tick)
					>= btn->config.debounce_release_ms) {
				enter_state(btn, BTN_STATE_RELEASED);
			}
		} else {
			// still holding
			btn->debounce_start_tick = 0;
		}
		break;
	case BTN_STATE_RELEASED:
//		enter_state_silent(btn, BTN_STATE_IDLE);
		enter_state(btn, BTN_STATE_IDLE);
		break;

	default:
		btn->current_state = BTN_STATE_IDLE;
		btn->debounce_start_tick = 0;
		break;
	}
}

enum button_state_t button_get_state(const struct button_t *btn) {
	return btn->current_state;
}

bool button_is_down(const struct button_t *btn) {
	// change to use stdbool according to zephyros docs
	return (btn->current_state == BTN_STATE_PRESSED
			|| btn->current_state == BTN_STATE_HOLD) ? true : false;
}
