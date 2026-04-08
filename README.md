# Temperature monitor

This project is showcase for all the things im learning on my internship currently. So far there is freeRTOS involved,
latest change was TMP75 drivers that were written with the help of my mentor.

TODO: will update as i learn

### Button state machine

Possible states and their transitions:

* IDLE
* IDLE -> PRESSED
* PRESSED
* PRESSED -> HOLD
* PRESSED -> RELEASED
* HOLD
* HOLD -> RELEASED
* RELEASED
* RELEASED -> IDLE


#### button.h briefdown
If you want to define additional states you can do so in:  
```C
enum button_state_t { ... };
```


Following structure is used to configure button settings for the debounce press, release period and how much ms do you want button to be help to go into held state
```c
struct button_config_t { ...}; 
```

This is used to create button, check btn_init() function to get more insight:
```c
struct button_t { ... };
```

Initializes the button with the passed down arguments
User passes function pointers to the read_pin and get_tick_ms depending on what implementation he needs at the moment
Initialize the button. Takes button pointer, function pointer to user's read pin fn, function pointer to get tick ms, config, optional user data. For the last pass in NULL, this is TODO currenty:
```c
void button_init(struct button_t *btn, uint8_t (*read_pin)(void),
  uint32_t (*get_tick_ms)(void), const struct button_config_t *config,
  void *user_data);
```

Registers the callback function for the passed state
Callback can be NOT REGISTERED if the state doesnt exist or is outside of bounds(state < BTN_STATE_LEN)
```c
void button_register(struct button_t *btn, enum button_state_t state,
  button_callback_t callback);
```

Updates the button state
and executes the logic for that state
```c
void button_update(struct button_t *btn);
```

Returns current button state.
```c
enum button_state_t button_get_state(const struct button_t *btn);
```

User passes a function pointer to the button press definition. It gets called here and return true/false if the button is pressed
```c
bool button_is_down(const struct button_t *btn);
```