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
  

