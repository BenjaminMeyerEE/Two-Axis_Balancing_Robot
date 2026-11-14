# Two-Axis Balancing Robot

A robot that balances in pitch and roll. The two axes use different hardware: pitch
runs a brushless motor through a VESC over CAN, roll runs a brushed motor through an
H-bridge on a custom power board. Both close around an STM32G474 and an ICM-42688-P
IMU on a custom carrier board. Two custom 4-layer boards, designed in KiCad.

![Electrical architecture](docs/electrical-architecture.drawio.png)

<!-- TODO
     - mechanical: CAD screenshots once the design is finished
     - the Simulink model and the LQR weight-selection model, once cleaned up
     - fp-lib-table on both boards points at C:/Users/brmey/Downloads, so footprint
       libraries won't resolve on another machine
     - the carrier render uses a Nucleo-64 F401 STEP as a stand-in; same form factor
       as the G474RE but the silkscreen says F411 if you look closely
     images are generated, see docs/regenerate-images.md
-->

## Specifications

| Parameter | Value |
|---|---|
| Axes | Pitch and roll, separate drive hardware |
| Controller | STM32G474RET6 (Nucleo-G474RE on the carrier board) |
| IMU | ICM-42688-P over SPI, both interrupt lines broken out |
| Pitch drive | Brushless motor via VESC, commanded over CAN |
| Pitch feedback | TLE5012 magnetic encoder, SPI to the VESC |
| Roll drive | Brushed motor via TB6612FNG dual H-bridge |
| Roll feedback | Quadrature encoder into the carrier board |
| Battery | 3S LiPo, 11.1 V nominal |
| Carrier board | 101.6 × 92.9 mm, 4-layer |
| Power board | 50.0 × 42.9 mm, 4-layer |

## Status

Both custom PCBs are designed and the electrical architecture is laid out. Mechanical
design is partly finished.

I simulated the pitch axis in Simulink first, and that's what pushed me away from PID
and toward LQR. Wheel position and tilt are coupled through the dynamics, so tuning
them as separate loops meant the two kept fighting each other. Full state feedback
made more sense than trying to manage that interaction by hand.

What I'm working on now is the model itself: deriving the equations of motion with
Lagrangian mechanics, linearizing about the upright equilibrium, and designing a
discrete-time LQR with Bryson's rule setting the cost weights. That work is all in
MATLAB.

I've also started a rev 2 of the carrier board. It drops the Nucleo-G474RE and puts a
bare STM32G474RET6 (LQFP-64) directly on the board. The IMU, CAN transceiver, 3.3 V
LDO, roll encoder input and the 2×5 ribbon to the power board all carry over. The board
now has to provide what the Nucleo used to: an 8 MHz crystal for the HSE, an STDC14
connector for programming and debug with an ST-LINK, and a 2×8 header that breaks out
spare GPIO plus 3.3 V and 5 V. Without the Nucleo the board shrinks from
101.6 × 92.9 mm to 50 × 50 mm, and it's still 4-layer. Layout and routing are nearly
finished. The renders and layer plots under [Hardware](#hardware) are still rev 1.

## Repository layout

| Path | Contents |
|---|---|
| `hardware/two_axis_balancing_carrier/` | Carrier board rev 1 KiCad project (Nucleo-G474RE) |
| `hardware/two_axis_balancing_carrier_mcu_version/two_axis_balancing_carrier_mcu_version/` | Carrier board rev 2 KiCad project (bare STM32G474) |
| `hardware/two_axis_balancing_carrier_mcu_version/two_axis_balancing_carrier_mcu_version/bom/` | Interactive BOM for rev 2 (`ibom.html`) |
| `hardware/two_axis_balancing_power/` | Power board KiCad project |
| `docs/` | Architecture diagram, board renders, layer plots |
| `docs/regenerate-images.md` | How to regenerate the renders and layer plots |

## Hardware

Both boards are 4-layer. Every copper layer below is plotted from the top and
unmirrored, so features line up between layers.

### Carrier board

101.6 × 92.9 mm. Holds the Nucleo-G474RE and everything the control loop reads.

| | |
|---|---|
| ![Carrier board](docs/carrier-iso.png) | ![Carrier board, top](docs/carrier-top.png) |

The ICM-42688-P is on SPI (`CS`, `SCLK`, `SDI`, `SDO`) with `INT1` and `INT2` brought
out, so the loop can run off data-ready rather than polling. An SN65HVD230 with 120 Ω
termination puts the board on the CAN bus to the VESC. A MIC5219-3.3 makes the 3.3 V
rail from the 5 V coming off the power board.

Roll encoder channels come in here on `ENC_A` / `ENC_B`. Motor commands (`AIN1`,
`AIN2`, `PWMA`, `STBY`) and the battery signals go back to the power board over a 2×5
IDC ribbon. There are 13 test points, and the SPI, UART, encoder and rail pads are all
labelled on the silkscreen for bring-up.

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

Battery comes in on an XT60, behind a 3 A fuse, an AO3401A P-channel MOSFET for
reverse polarity, and a 10 V zener. An RPL-1.0-R module makes the 5 V rail and reports
`Buck_PG` back to the MCU. A TB6612FNG dual H-bridge drives the roll motor on
`MOTOR_P` / `MOTOR_N`.

Battery monitoring is done on this board rather than in firmware. A divider gives
`BAT_LEV`, an LM393 compares it against `BAT_REF`, and `BAT_LOW` goes back to the
carrier board. The MCU sees both the raw level and a latched low flag.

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
| Carrier | `J5` | IDC 2×5 | To the power board |
| Carrier | `J2` | JST XH, 4-pin | Roll encoder (`ENC_A`, `ENC_B`, 5 V, GND) |
| Carrier | `J1` | JST GH, 3-pin | CAN to the VESC (`CANH`, `CANL`, GND) |

The 2×5 ribbon is the only link between the two boards. It carries the 5 V rail and
ground, the four TB6612FNG control lines (`AIN1`, `AIN2`, `PWMA`, `STBY`) and the two
battery monitoring signals (`BAT_LEV`, `BAT_LOW`). VBAT never reaches the carrier
board, which only ever sees 5 V.
