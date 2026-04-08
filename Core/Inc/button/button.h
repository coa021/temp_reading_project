/*
 * button.h
 *
 *
 * Button with state machine.
 * Possible states:
 * IDLE
 * PRESSED
 * HOLD
 * RELEASED
 * and their transitions:
 * IDLE
 * IDLE -> PRESSED
 * PRESSED
 * PRESSED -> HOLD
 * PRESSED -> RELEASED
 * HOLD
 * HOLD -> RELEASED
 * RELEASED
 * RELEASED -> IDLE
 *
 *
 *  Created on: Mar 18, 2026
 *      Author: coa
 */

#ifndef INC_BUTTON_BUTTON_H_
#define INC_BUTTON_BUTTON_H_

#include "stm32f1xx_hal.h"

#include <stdbool.h>

// A5
#define BUTTON_GPIO_PORT GPIOA
#define BUTTON_GPIO_PIN GPIO_PIN_5

enum button_state_t {
	BTN_STATE_IDLE = 0, BTN_STATE_PRESSED, BTN_STATE_HOLD, BTN_STATE_RELEASED,

	/* only add new states above*/
	BTN_STATE_LEN
};

typedef void (*button_callback_t)(void *user_data);

struct button_config_t {
	uint32_t debounce_press_ms;
	uint32_t debounce_release_ms;
	uint32_t hold_threshold_ms;
};

struct button_t {
	uint8_t (*read_pin)(void);
	uint32_t (*get_ticks_ms)(void);

	enum button_state_t current_state;
	enum button_state_t previous_state;

	uint32_t state_enter_tick;
	uint32_t debounce_start_tick;

	struct button_config_t config;

	button_callback_t callbacks[BTN_STATE_LEN];

	void *user_data;
	uint8_t hold_fired; // guard, fire once per press
};

/**
 * @brief Initializes button
 *
 * Initializes the button with the passed down arguments
 * User passes function pointers to the read_pin and get_tick_ms depending on what implementation he needs at the moment
 *
 * @param[in]  btn   Pointer to the button.
 * @param[in]  read_pin   Function pointer to the user's read pin function
 * @param[in]  get_tick_ms   Function pointer to the user's get tick ms function
 * @param[in]  config   User custom config.
 * @param[in]  user_data   Excess, dont use for now. TODO: copied from a guy's repo delete it.
 *
 * @return
 */
void button_init(struct button_t *btn, uint8_t (*read_pin)(void),
		uint32_t (*get_tick_ms)(void), const struct button_config_t *config,
		void *user_data);

/**
 * @brief Register button callback
 *
 * Registers the callback function for the passed state
 * Callback can be NOT REGISTERED if the state doesnt exist or is outside of bounds(state < BTN_STATE_LEN)
 *
 * @param[in]  btn   Pointer to the button.
 * @param[in]  state   Indicates for which state to register the action
 * @param[in]  callback   Function that executes on the passed state
 *
 * @return void
 */
void button_register(struct button_t *btn, enum button_state_t state,
		button_callback_t callback);

/**
 * @brief Update button state
 *
 * Updates the button state
 * and executes the logic for that state
 *
 * @param[in]  btn   Pointer to the button.
 *
 * @return void
 */
void button_update(struct button_t *btn);

/**
 * @brief Returns current button state.
 *
 * Returns current button state.
 *
 * @param[in]  btn   Pointer to the button.
 *
 * @return button state
 */
enum button_state_t button_get_state(const struct button_t *btn);

/**
 * @brief Checks if the button is pressed
 *
 * User passes a function pointer to the button press definition. It gets called here and return true/false if the button is pressed
 *
 * @param[in]  btn   Pointer to the button.
 *
 * @return true/false If the button is pressed or not.
 */
bool button_is_down(const struct button_t *btn);

#endif /* INC_BUTTON_BUTTON_H_ */
