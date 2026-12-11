![logo](README%20images/the%20actual%20logo.png)
# The SquirclePad
A macropad with a bunch of layers, that so happens to be shaped like a squircle
![Hackpad](https://hackatime.hackclub.com/api/v1/badge/U0BMU5XME31/yApple11/SquirclePad)

## But what does it really look like
What it **all** should look like fully assembled
![logo](README%20images/full%20assembly%20angled.png)
what the **case assembly** should look like
![logo](README%20images/case%20assembly.png)
What the **pcb** will look like
![logo](README%20images/front%20pcb%20view.png)
![logo](README%20images/back%20pcb%20view.png)
What the **creation of the pcb** looked like
![logo](README%20images/pcb%20photo.png)
![logo](README%20images/Schematic%20photo.png)

## What's special here
This macropad is made to have as much functionality as possible in the smallest package, so it has 5 layers, all reprogrammable through QMK. The six buttons also aren't in a matrix (each one has its own pin), making it easier to reprogram.

## Why was this even made
As part of [Hack Club's](https://hackclub.com/) awesome [hackpad program](https://hackpad.hackclub.com/)

## How is this used
Clicking the rotary encoder goes to the next layer, and holding it down jumps back to the base layer. Turning it adjusts the volume, except on the Math layer, where it moves the cursor left/right, and the Onshape layer, where it scrolls to zoom.
The first LED is always green for power, and the rest show which layer you're on.
These layers include...
### Base
1 white LED, the absolute base

| Lock screen | Close tab | New tab |
|:-:|:-:|:-:|
| Claude duet | Launchpad | Raycast |

### Math
2 blue LEDs, used for when i'm doing math

| + | − | ^ |
|:-:|:-:|:-:|
| × | ÷ | √ |

### Onshape
3 orange LEDs, used in onshape for CAD

| sketch | line | dimension |
|:-:|:-:|:-:|
| equal | fillet | extrude |

### Music
4 purple LEDs, pretty obvious what it's for

| Previous | Play/Pause | Next |
|:-:|:-:|:-:|
| Mute | Rewind | Fast forward |

### Writing
5 white LEDs

| Copy | Paste | Formatted paste |
|:-:|:-:|:-:|
| Claude duet | Play/Pause | Next |

## Future plans
I want to make the layers more functional at some point and give the lights cool animations one day. If I ever learn swift I will also make an app to assign keys to apps with a better ui and stuff like that.
