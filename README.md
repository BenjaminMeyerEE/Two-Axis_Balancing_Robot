# Two-Axis Balancing Robot

A one-wheeled robot that balances in pitch and roll. The two axes use different
hardware. Pitch drives the wheel with a brushless motor through a VESC over CAN. Roll
slides a steel mass sideways along a linear rail using a brushed gearmotor and an
H-bridge on a custom power board. Both loops run on an STM32G473 with an ICM-42688-P
IMU on a custom carrier board. The two boards are 4-layer and designed in KiCad, and
the frame is 3D printed.

![Electrical architecture](docs/electrical-architecture.drawio.png)

<!-- TODO
     - fp-lib-table on both boards points at C:/Users/brmey/Downloads (ICM-42688-P on the
       carrier, RPL-1.0-R and the 470 uF capacitor on the power board), so those footprint
       libraries won't resolve on another machine
     - carrier board: test point pads are in the schematic but not on the board yet
     images are generated, see docs/regenerate-images.md
-->

## Specifications

| Parameter | Value |
|---|---|
| Layout | One wheel. Pitch is balanced by the wheel and roll by a sliding mass |
| Controller | STM32G473RET6 (LQFP-64) directly on the carrier board |
| IMU | ICM-42688-P over SPI, both interrupt lines connected |
| Pitch drive | SunnySky X2216 brushless motor via a Flipsky Mini FSESC4.20 (VESC), commanded over CAN |
| Pitch feedback | AS5047P magnetic encoder, SPI to the VESC |
| Roll drive | Pololu 25D brushed gearmotor moving a 342 g steel mass along an MGN9 rail by belt, driven by a DRV8874 H-bridge with built-in current sense and current limit |
| Roll feedback | Quadrature encoder on the gearmotor into the carrier board, plus a limit switch at each end of the travel |
| Battery | 3S LiPo, 11.1 V nominal, 2200 mAh |
| Carrier board | 50 × 50 mm, 4-layer |
| Power board | 50.0 × 42.9 mm, 4-layer |

## Status

Both custom PCBs are laid out and routed. The mechanical design is modeled in CAD, and
I'm printing and assembling it now.

I simulated the pitch axis in Simulink first, and that's what pushed me away from PID
and toward LQR. Wheel position and tilt are coupled through the dynamics, so tuning
them as separate loops meant the two kept fighting each other. Full state feedback
made more sense than trying to manage that interaction by hand.

The equations of motion are derived for both axes with Lagrangian mechanics and
linearized about the upright equilibrium. They are summarized under
[Equations of motion](#equations-of-motion). The pitch controller is an LQR with
Bryson's rule setting the cost weights. Right now I'm tuning it in simulation, by
pushing the Simscape model of the robot and finding the biggest push it recovers from.
The roll controller is next. Neither controller is in the firmware yet.

The carrier board is on rev 2. Rev 1 used a Nucleo-G474RE. Rev 2 drops it and puts a
bare STM32G473RET6 directly on the board, which shrinks it from 101.6 × 92.9 mm to
50 × 50 mm. The rev 1 project is kept in the repository for reference only. It will not be built, and it does not work with the current power board, because its ribbon is still wired for the old TB6612FNG driver. I reworked the
power board at the same time and changed the roll motor driver from a TB6612FNG to a
DRV8874, which adds a current reading and a built-in current limit.

## Repository layout

| Path | Contents |
|---|---|
| `hardware/two_axis_balancing_carrier_mcu_version/two_axis_balancing_carrier_mcu_version/` | Carrier board KiCad project (rev 2, bare STM32G473) |
| `hardware/two_axis_balancing_carrier_mcu_version/two_axis_balancing_carrier_mcu_version/bom/` | Interactive BOM for the carrier board (`ibom.html`) |
| `hardware/two_axis_balancing_power/` | Power board KiCad project |
| `hardware/two_axis_balancing_power/lib/` | DRV8874 symbol, footprint and 3D model |
| `hardware/two_axis_balancing_carrier/` | Carrier board rev 1 (Nucleo-G474RE), superseded and not built. Its ribbon pinout does not match the current power board |
| `mechanical/` | Assembly STEP, printable STLs, mechanical parts and printing notes |
| `controls/` | The dynamics model and controller design: the derivation, the MATLAB scripts and the Simulink models |
| `controls/derivation/` | Equations of motion, as LaTeX source and PDF, plus scans of the handwritten notes |
| `controls/sim/` | The Simscape Multibody model of the robot and the pitch controller design. `robot_plant_block.slx` is the plant, and both models use it: `robot_plant.slx` is the plant alone, for checking the equations of motion against, and `robot_balance.slx` puts the pitch LQR and tilt estimator around it. `MATLAB_Derivation.m` builds the pitch state-space model and the LQR gain. `Push_Test.m` runs push tests on the balance model, using `pushSweep.m`, `variableSweep.m` and `lqrWith.m`. `geometry/` holds the STLs the plant displays |
| `firmware/` | STM32CubeMX project for the carrier board's STM32G473, built with STM32CubeIDE. It has drivers for the IMU, the wheel controller on CAN, the slider motor and its encoder, and the limit switches, with a 1 kHz loop and safety checks around them. The balance controller is not written yet |
| `BOM.md`, `BOM-digikey.csv`, `BOM-lcsc.csv` | Bill of materials with every part, where to order it, prices and shipping |
| `docs/` | Architecture diagram, board renders, layer plots |
| `docs/regenerate-images.md` | How to regenerate the renders and layer plots |

## Equations of motion

I derived both axis models by hand with Lagrangian mechanics. The full working,
step by step, is in
[`controls/derivation/derivation.pdf`](controls/derivation/derivation.pdf), and scans of
the handwritten notes are in
[`controls/derivation/handwritten-notes.pdf`](controls/derivation/handwritten-notes.pdf).
This is the short version.

The pitch axis is a wheel with the body riding on its axle. It has two coordinates,
both measured from vertical: the wheel angle $\theta$ and the body angle $\phi$. The
motor sits between the two, so the angle it turns through is $\psi = \theta - \phi$.

<img src="controls/derivation/pitch-coordinates.png" alt="Pitch-axis coordinates" width="560">

| Symbol | Meaning |
|---|---|
| $m_B$, $I_B$ | Mass of the body, and its moment of inertia about its center of mass |
| $m_w$, $I_w$ | Mass of the wheel, and its moment of inertia about the axle |
| $h_w$ | Wheel radius, which is also the axle height |
| $l$ | Distance from the axle to the body's center of mass |
| $\tau$ | Motor torque on the wheel. The body gets the same torque in the other direction |

The wheel rolls without slipping, so the axle moves $h_w\theta$ along the ground and
the body's center of mass sits $l\sin\phi$ ahead of it and $l\cos\phi$ above it. That
gives the kinetic and potential energy:

```math
T = \tfrac{1}{2}\big[(m_B + m_w)h_w^2 + I_w\big]\dot\theta^2
  + \tfrac{1}{2}\big[m_B l^2 + I_B\big]\dot\phi^2
  + m_B h_w l\cos(\phi)\,\dot\theta\dot\phi
```

```math
U = m_w g h_w + m_B g\,(l\cos\phi + h_w)
```

Applying the Euler-Lagrange equation to $\mathcal{L} = T - U$ for each coordinate, with
$\tau$ acting on the wheel and $-\tau$ on the body, gives the two equations of motion:

```math
\begin{aligned}
\tau &= \big[(m_B + m_w)h_w^2 + I_w\big]\ddot\theta + m_B h_w l\cos(\phi)\,\ddot\phi - m_B h_w l\sin(\phi)\,\dot\phi^2 \\
-\tau &= \big[m_B l^2 + I_B\big]\ddot\phi + m_B h_w l\cos(\phi)\,\ddot\theta - m_B g l\sin(\phi)
\end{aligned}
```

Collected into matrix form:

```math
\begin{bmatrix} (m_B + m_w)h_w^2 + I_w & m_B h_w l\cos\phi \\ m_B h_w l\cos\phi & m_B l^2 + I_B \end{bmatrix}
\begin{bmatrix} \ddot\theta \\ \ddot\phi \end{bmatrix}
= \begin{bmatrix} m_B h_w l\sin(\phi)\,\dot\phi^2 \\ m_B g l\sin\phi \end{bmatrix}
+ \begin{bmatrix} 1 \\ -1 \end{bmatrix}\tau
```

The off-diagonal term $m_B h_w l\cos\phi$ is the coupling between the wheel and the
body. It is why the two can't be tuned as separate loops.

Linearized about upright:

```math
\begin{bmatrix} (m_B + m_w)h_w^2 + I_w & m_B h_w l \\ m_B h_w l & m_B l^2 + I_B \end{bmatrix}
\begin{bmatrix} \ddot\theta \\ \ddot\phi \end{bmatrix}
= \begin{bmatrix} 0 & 0 \\ 0 & m_B g l \end{bmatrix}
\begin{bmatrix} \theta \\ \phi \end{bmatrix}
+ \begin{bmatrix} 1 \\ -1 \end{bmatrix}\tau
```

The roll axis has two coordinates: the slider position $x_s$ and the
roll angle $\gamma$. The tire's crown rolls on the ground as an arc of radius $r_c$
about its center $C$.

<img src="controls/derivation/roll-coordinates.png" alt="Roll-axis coordinates" width="400">

| Symbol | Meaning |
|---|---|
| $m_f$ | Mass of everything except the slider, wheel included |
| $m_s$ | Mass of the slider |
| $r_c$ | Crown radius, which is also the height of $C$ |
| $h_f$, $h_s$ | Distance along the body from $C$ to the frame's and the slider's center of mass |
| $I_f$, $I_s$ | Roll moment of inertia of the frame (wheel included) and of the slider, each about its own center of mass |

With $+y$ to the left and $x_s$ positive along $+y$, the crown rolls without slipping, so
$C$ sits at $(r_c\gamma,\ r_c)$. The frame's center of mass is $h_f$ up the body from
$C$, and the slider is $h_s$ up the body and $x_s$ along the rail:

```math
\vec{r}_f = \begin{bmatrix} r_c\gamma + h_f\sin\gamma \\ r_c + h_f\cos\gamma \end{bmatrix}
\qquad
\vec{r}_s = \begin{bmatrix} r_c\gamma + h_s\sin\gamma + x_s\cos\gamma \\ r_c + h_s\cos\gamma - x_s\sin\gamma \end{bmatrix}
```

Differentiating and squaring, the frame's speed has the same form as the pitch body's.
The slider picks up its own $\dot x_s^2$ and a coupling to the roll rate:

```math
|\dot{\vec r}_s|^2 = \dot\gamma^2\big[r_c^2 + h_s^2 + x_s^2 + 2r_ch_s\cos\gamma - 2r_cx_s\sin\gamma\big] + \dot x_s^2 + 2\dot\gamma\,\dot x_s\big[h_s + r_c\cos\gamma\big]
```

The frame (with the wheel) and the slider both turn at $\dot\gamma$, with moments of
inertia $I_f$ and $I_s$ about their own centers of mass. That gives the kinetic and
potential energy:

```math
\begin{aligned}
T &= \tfrac{1}{2}\big[m_f(r_c^2 + h_f^2 + 2h_fr_c\cos\gamma) + m_s(r_c^2 + h_s^2 + x_s^2 + 2r_ch_s\cos\gamma - 2r_cx_s\sin\gamma) + I_f + I_s\big]\dot\gamma^2 \\
&\quad + \tfrac{1}{2}m_s\dot x_s^2 + m_s(h_s + r_c\cos\gamma)\,\dot\gamma\,\dot x_s
\end{aligned}
```

```math
U = m_f g\,(r_c + h_f\cos\gamma) + m_s g\,(r_c + h_s\cos\gamma - x_s\sin\gamma)
```

Calling the $\dot\gamma^2$ bracket of $T$ $J$ (the robot's moment of inertia about the
contact point) and the $\dot\gamma\dot x_s$ bracket $K = m_s(h_s + r_c\cos\gamma)$, the
Euler-Lagrange equations give the two equations of motion. The belt force $F$ acts between
the slider and the frame, so it only shows up in the slider equation:

```math
\begin{aligned}
F &= m_s\ddot x_s + m_s(h_s + r_c\cos\gamma)\,\ddot\gamma - m_s x_s\dot\gamma^2 - m_s g\sin\gamma \\
0 &= J\ddot\gamma + m_s(h_s + r_c\cos\gamma)\,\ddot x_s
  - \big[m_f h_f r_c\sin\gamma + m_s r_c(h_s\sin\gamma + x_s\cos\gamma)\big]\dot\gamma^2 \\
  &\quad + 2m_s(x_s - r_c\sin\gamma)\,\dot x_s\dot\gamma
  - m_f g h_f\sin\gamma - m_s g(h_s\sin\gamma + x_s\cos\gamma)
\end{aligned}
```

The slider is driven by an inner loop on its encoder, so the roll controller commands the
slider's acceleration $a_s = \ddot x_s$ directly and the slider equation only sizes the
motor. Linearizing the roll equation about upright and solving for $\ddot\gamma$, with
state $x = [x_s,\ \gamma,\ \dot x_s,\ \dot\gamma]$:

```math
\dot x =
\begin{bmatrix}
0 & 0 & 1 & 0 \\
0 & 0 & 0 & 1 \\
0 & 0 & 0 & 0 \\
\frac{m_s g}{J_0} & \frac{g(m_f h_f + m_s h_s)}{J_0} & 0 & 0
\end{bmatrix} x
+ \begin{bmatrix} 0 \\ 0 \\ 1 \\ -\frac{m_s(r_c + h_s)}{J_0} \end{bmatrix} a_s
\qquad
J_0 = m_f(r_c + h_f)^2 + m_s(r_c + h_s)^2 + I_f + I_s
```

$J_0$ is the robot's moment of inertia about the contact point when upright.

## Hardware

Both boards are 4-layer. Every copper layer below is plotted from the top and
unmirrored, so features line up between layers.

### Carrier board

50 × 50 mm. Holds the STM32G473RET6 and everything the control loop reads.

| | |
|---|---|
| ![Carrier board](docs/carrier-iso.png) | ![Carrier board, top](docs/carrier-top.png) |

The MCU runs from an 8 MHz crystal and is programmed and debugged through an STDC14
connector, which carries SWD, SWO, reset and the ST-LINK's virtual COM port. A
MIC5219-3.3 makes the 3.3 V rail from the 5 V coming off the power board. The analog
supply pins are filtered with ferrite beads.

The ICM-42688-P is on SPI (`CS`, `SCLK`, `SDI`, `SDO`) with `INT1` and `INT2`
connected, so the loop can run off data-ready instead of polling. An SN65HVD230 with
120 Ω termination puts the board on the CAN bus to the VESC.

The roll encoder channels come in on `ENC_A` and `ENC_B`, each through a 10 kΩ and
100 pF filter. The two limit switches on the slider are wired in series to their own
connector. The motor commands (`MOTOR_PWM`, `MOTOR_DIR`, `MOTOR_NSLEEP`), the motor
current reading (`MOTOR_ISENSE`) and the battery signals go to and from the power board
over a 2×5 IDC ribbon. A 2×8 header breaks out eleven spare GPIO with 3.3 V, 5 V and
ground. There are two status LEDs, heartbeat and fault.

| Function | MCU pins |
|---|---|
| IMU SPI | `PA5` SCLK, `PA6` SDO, `PA7` SDI, `PB12` CS |
| IMU interrupts | `PA1` INT1, `PC2` INT2 |
| CAN | `PA11` RX, `PA12` TX |
| Roll encoder | `PB6` A, `PB7` B |
| Limit switches | `PB5` |
| Roll motor | `PC0` PWM, `PB13` DIR, `PB15` NSLEEP, `PB14` ISENSE (analog) |
| Battery | `PA0` BAT_LEV (analog), `PC3` BAT_LOW |
| LEDs | `PC6` heartbeat, `PA8` fault |
| Debug | `PA13` SWDIO, `PA14` SWCLK, `PB3` SWO, `PA2` / `PA3` UART |
| Spare, on the 2×8 header | `PA9`, `PA10`, `PB10`, `PB11`, `PC4`, `PC5`, `PC8`, `PC9`, `PC10`, `PC11`, `PC12` |

| `F.Cu` | `In1.Cu` |
|---|---|
| ![F.Cu](docs/carrier-layer-f-cu.svg) | ![In1.Cu](docs/carrier-layer-in1-cu.svg) |

| `In2.Cu` | `B.Cu` |
|---|---|
| ![In2.Cu](docs/carrier-layer-in2-cu.svg) | ![B.Cu](docs/carrier-layer-b-cu.svg) |

### Power board

50.0 × 42.9 mm. Takes the battery in and handles everything that touches VBAT.

| | |
|---|---|
| ![Power board](docs/power-iso.png) | ![Power board, top](docs/power-top.png) |

The battery comes in on an XT60. It goes through a 3 A resettable fuse and an AO3401A
P-channel MOSFET for reverse polarity protection, with a 10 V zener protecting the
MOSFET gate. An RPL-1.0-R module makes the 5 V rail, and its power-good output is on a
test point. A DRV8874 H-bridge drives the roll motor on `MOTOR_P` and `MOTOR_N` in
phase/enable mode. `MOTOR_PWM` is the PWM input (EN), `MOTOR_DIR` is the direction (PH)
and `MOTOR_NSLEEP` is the wake line (nSLEEP, high to run). `MOTOR_ISENSE` carries the
driver's current output back to the MCU. That is the IPROPI pin, which gives 1.23 V per
amp across 2.7 kΩ. The driver also limits the motor current to 2.4 A on its own.

Battery monitoring is done on this board instead of in firmware. A divider gives
`BAT_LEV`, which is 0.175 × VBAT, so 2.2 V at a full 12.6 V. An LM393 compares it
against a reference taken from the 5 V rail. `BAT_LOW` goes high when the battery falls
below about 10.4 V and clears again above about 10.7 V. An LED on the board lights
while it is low. The MCU sees both the raw level and the low flag.

Nine test pads bring out the rails and the signals for bring-up. Each one is labeled
with its signal on the silkscreen.

| `F.Cu` | `In1.Cu` |
|---|---|
| ![F.Cu](docs/power-layer-f-cu.svg) | ![In1.Cu](docs/power-layer-in1-cu.svg) |

| `In2.Cu` | `B.Cu` |
|---|---|
| ![In2.Cu](docs/power-layer-in2-cu.svg) | ![B.Cu](docs/power-layer-b-cu.svg) |

### Connectors

| Board | Ref | Connector | Carries |
|---|---|---|---|
| Power | `J1` | XT60 | 3S battery in |
| Power | `J3` | JST XH, 2-pin | Roll motor out (`MOTOR_P` / `MOTOR_N`) |
| Power | `J2` | IDC 2×5 | To the carrier board |
| Carrier | `J2` | IDC 2×5 | To the power board |
| Carrier | `J3` | JST XH, 4-pin | Roll encoder (5 V, GND, `ENC_A`, `ENC_B`) |
| Carrier | `J6` | JST XH, 2-pin | Slider limit switches, in series (GND, `PB5`) |
| Carrier | `J1` | JST XH, 4-pin | CAN to the VESC (`CANH`, `CANL`, GND, pin 4 unused) |
| Carrier | `J4` | STDC14 | Programming and debug with an ST-LINK |
| Carrier | `J5` | Pin header 2×8 | Spare GPIO, 3.3 V, 5 V, GND |

The 2×5 ribbon is the only link between the two boards and is wired pin for pin. VBAT
never reaches the carrier board. It only sees 5 V.

| Pin | Signal | Pin | Signal |
|---|---|---|---|
| 1 | 5 V | 2 | GND |
| 3 | `BAT_LEV` | 4 | `BAT_LOW` |
| 5 | `MOTOR_NSLEEP` | 6 | GND |
| 7 | `MOTOR_ISENSE` | 8 | `MOTOR_DIR` |
| 9 | `MOTOR_PWM` | 10 | GND |

## Mechanical

| | |
|---|---|
| ![Robot assembly, from the back](docs/robot-iso.png) | ![Robot assembly, back view from above](docs/robot-back.png) |

<img src="docs/robot-exploded.png" alt="Exploded view from the same angle as the first picture: the top frame with the deck and boards, the roll mechanism, the lower frame with the shelf, and the wheel mount, each opened up a little, with the small screws left out" width="560">

The frame is 3D printed. The square posts and rails are PLA-CF and are joined by corner
junctions. The mechanism parts are PETG and the tire is TPU. The wheel sits in the
middle on the brushless motor, with an outboard bearing and the magnetic encoder on the
far side. The roll mass rides on an MGN9H carriage above the wheel and is pulled along
a 200 mm rail by a GT2 belt from the gearmotor. The two boards sit on the top deck, and
the battery and VESC sit on the shelf below.

The boards are red in the model because I ordered them with red solder mask. The board
renders above are straight from KiCad, which draws them in its default green.

| File | Contents |
|---|---|
| `mechanical/out/robot_v2.step` | The full assembly |
| `mechanical/out/stl_v2/to_print/` | One STL per printed shape. Each file name starts with the material and color, then the number to print, so the folder sorts by filament |
| `mechanical/BOM.md` | The mechanical parts, the fasteners, and where each vendor model came from |
| `mechanical/PRINTING.md` | Materials, print orientation and assembly order |
