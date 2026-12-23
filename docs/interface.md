# From a button press to a screen update

[Project overview](../README.md)

I found it useful to think of the interface as three separate jobs.

1. **Read input.** Decide whether a change at a button represents a new press.
2. **Update state.** Decide which menu item or status screen should be active.
3. **Draw feedback.** Show the current state on the OLED so the user can see what happened.

## What each check can tell me

| Observation to look for | What it would support | What remains uncertain |
| --- | --- | --- |
| One press advances one menu item | Input filtering and navigation worked for that press | Behaviour during fast or extended presses |
| A new message appears on the OLED | The display received an update | Whether the message accurately reflects the peripheral state |
| A peripheral responds to a local check | The controller received a response | Whether a Bluetooth connection exchanged data successfully |

These are review criteria. I have not recorded a pass or fail for these checks in this repository.

## What I would improve

I would give each diagnostic message a clear source, such as “Display updated” or “Peripheral check failed”. For a future version, I would also record the time and expected outcome of each test. That would make it easier to distinguish a menu bug from a communication problem.
