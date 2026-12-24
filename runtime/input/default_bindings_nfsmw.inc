// Default bindings.ini, from the owner's control list (Control Type 1, 2026-12-23; docs/open-items.md
// lists the entries still to be checked in the game). Included by bindings.cpp.
R"BKBINDINGS(# Need for Speed Most Wanted keyboard and mouse bindings (user 0). Edit and restart the game.
# Each line: Control = input[, input...]. Inputs are SDL key names (W, Space, Left Ctrl,
# Left Shift, Return, Escape, Up, ...) or Mouse Left / Mouse Right / Mouse Middle / Mouse X1 /
# Mouse X2. A control left empty is unbound. A gamepad works at the same time.

# Driving (the game's Control Type 1)
RightTrigger = W
LeftTrigger = S
MoveLeft = A
MoveRight = D
# Handbrake; select in menus
A = Space, Return
# Nitrous; back in menus
B = Left Shift, Backspace
# Speedbreaker
X = E
# Rear view (LB or Y); stats, sell car in menus
LB = Q
Y = C
# Change camera
RB = V
# Shift up and down (manual gears, drag races)
LookUp = R
LookDown = F
# Reset car
Back = T
# Pause
Start = Escape
# Enter shop or event / Blacklist / world map / messages; menu navigation
DpadUp = Up
DpadDown = Down
DpadLeft = Left
DpadRight = Right
# Change song
LeftStickClick = M
MenuBack = Escape

# Moving the mouse during a race. off: it does nothing. on: it drives the right stick, so a push
# up or down shifts gear (full deflection at 1500 / MouseSensitivity counts per second).
MouseShift = off
MouseSensitivity = 1.0
InvertY = false

# Gamepads with a gyroscope (DualSense, DualShock 4, Switch Pro, Steam Deck): turning the
# controller moves the camera, GyroSensitivity degrees per degree. InvertY applies too.
GyroAim = on
GyroSensitivity = 1.0
# DualSense adaptive triggers: resistance on both triggers, and a vibrating trigger while the
# game rumbles the controller.
AdaptiveTriggers = on
# The mouse in the game's menus: the row under the cursor is selected, a left click picks it,
# right click goes back, the wheel moves up and down.
MenuMouse = on
# Split Screen with the keyboard and one controller. on: the keyboard is player 1 and the first
# controller is player 2. off: the keyboard and the first controller are both player 1.
KeyboardSeparate = off
# Button prompts in the menus and on screen: auto (the symbols of the gamepad last used:
# PlayStation for a DualShock 4 or DualSense, Xbox for others), xbox or playstation.
ButtonPrompts = auto
)BKBINDINGS"
