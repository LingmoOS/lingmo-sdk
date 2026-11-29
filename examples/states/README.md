# Control states

A one-page preview of every control the toolkit animates, shown in the states
a change is judged by: idle, hover, pressed, focused and disabled, in both
style levels (Classic and Glass). It exists so that a change to a widget's
drawing or motion can be looked at in one command instead of being hunted for
in a session.

## Capturing

```sh
cmake --build build --target lingmo-sdk-states
mkdir -p preview
build/examples/lingmo-sdk-states --capture=preview
```

The capture runs on the headless platform and writes, at 2× scale:

| File | What it shows |
| --- | --- |
| `states-classic-idle.png` | Everything at rest; the focused button carries its ring |
| `states-classic-hover.png` | The pointer on the wide button, past the 110ms hover |
| `states-classic-press.png` | The same button pressed, the ripple caught halfway out |
| `states-glass-idle.png` | The page in the Glass style |
| `states-glass-press.png` | Glass, pressed |

The pointer states go through `TestInput`, the same path a real pointer takes,
and the frames advance by fixed steps, so the ripple lands at the same phase
on every run and two captures can be compared pixel for pixel.

## Looking at it live

```sh
build/examples/lingmo-sdk-states            # Classic
build/examples/lingmo-sdk-states --glass    # Glass
build/examples/lingmo-sdk-states --dark     # Dark
```

<kbd>Ctrl</kbd>+<kbd>Q</kbd> quits.

## Found by this page

- `SegmentedControl` measured itself from the sum of its labels but then split
  the width equally, so uneven labels were truncated (`Day Week Mo…`). Its
  size hint now takes the widest label times the count; this page is what
  caught it, and the `Day | Week | Month` row is the case that shows it.
- In the Glass style the edge highlight is a uniform stroke, so a light
  background leaves no top-lit edge; the drop shadow reads stronger than the
  material does. Not fixed yet.
