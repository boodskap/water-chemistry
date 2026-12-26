# Water Chemistry Sensor

A small solar box that you can print and build yourself. Probes on cables hang from it into the water and measure **pH, conductivity, ORP (redox) and temperature**. It sends the readings by LoRa to a [receiver](https://github.com/boodskap/lora-receiver) or to a LoRaWAN gateway, and the receiver can pass them on to [Boodskap](https://boodskap.io), an IoT platform.

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes. Companies are welcome to take it further: see [To make this a product](#to-make-this-a-product).

**Who it is for:** fish and shrimp farms, hydroponics and greenhouses, irrigation, cooling towers and boiler rooms, effluent and sewage treatment, textile and dye works, food plants (utility water only), rainwater and lake projects, schools and laboratories. It shows how water changes over days, where nobody measures more than once a week.

> [!WARNING]
> **What it must not be used for**
> - **Deciding that water is safe to drink.** Water can have a perfect pH and conductivity and still carry germs, arsenic or pesticides. Only a laboratory test can tell.
> - **Judging chlorine or disinfection.** [ORP is not a chlorine figure](#orp-is-not-chlorine). Test a pool with a chlorine test.
> - **Switching dosing pumps, or protecting people, animals or machines.** Probes drift and clog, and reports come minutes apart and can get lost. Never use it for machine protection, an emergency stop, or in place of a certified alarm.
> - **Explosive areas,** such as closed sewage pits, digesters and solvent tanks.
> - **Pipes under pressure, hot water above 50 °C, or strong acids and alkalis.** The probes only hang in open water here.
> - **Proof for an authority.** It is not an approved meter.

## What it does

- **Reads four things in one go,** every 15 minutes, or as often as you choose from once a minute to twice a day.
- **Keeps the probes from disturbing each other.** The conductivity probe gets its current only when the others are not being read, and never direct current.
- **Is calibrated from the receiver's web page or over USB,** with bought liquids. It refuses a calibration that cannot be right.
- **Says so when a probe looks wrong,** and leaves that reading out instead of showing a wrong one. It cannot notice everything: see [What it cannot notice](#what-it-cannot-notice).
- **Lets you leave out a probe.** ORP costs the most and few need it.
- **Runs on sunlight.** A small panel on top charges a 500 mAh battery inside.
- **Two ways to send.** The [LoRa Receiver](https://github.com/boodskap/lora-receiver) or a LoRaWAN gateway. You can switch later without opening the case.

```mermaid
flowchart LR
  P[pH, conductivity, ORP and temperature probes in the water] -- cables --> A[Solar case on a pole or wall]
  A -- LoRa --> R[Receiver]
  A -. or LoRaWAN .-> G[Gateway and network server]
  R --> D[Display and web page]
  R -- Wi-Fi --> B[Boodskap]
  G --> B
```

## Contents

[How it fits together](#how-it-fits-together) · [How it works](#how-it-works) · [Choosing the probes](#choosing-the-probes) · [Parts and cost](#parts-and-cost) · [Printing](#printing) · [Wiring](#wiring) · [Circuit board](#circuit-board) · [Loading the firmware](#loading-the-firmware) · [Assembly](#assembly) · [Fitting it](#fitting-it) · [Setting it up](#setting-it-up) · [Calibrating](#calibrating) · [Looking after the probes](#looking-after-the-probes) · [LoRaWAN](#using-a-lorawan-gateway) · [Battery](#battery-life) · [Limits](#limits-and-cautions) · [Packaging](#packaging) · [To make this a product](#to-make-this-a-product)

## How it fits together

![Cutaway of the water chemistry sensor on a pole: the solar case with its circuit board and battery, on a printed shelf that holds the probes' sockets](docs/images/cutaway.png)

![Exploded view of the water chemistry sensor with every part named](docs/images/exploded.png)

The pictures are drawn from the 3D model, with the pole and the cables shown short and without the probes at their ends. They show the [circuit board](#circuit-board); a hand-wired unit has loose boards instead. Small details on the bought parts are simplified, and yours may look different.

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

## How it works

**pH and ORP.** A pH probe is a tiny battery that gives about 59 mV for each step of pH, through glass that lets almost no current pass. An ORP probe gives a voltage between a platinum tip and its reference. Four amplifiers that take next to no current pass both on to a 16-bit converter.

**Two probes in the same water disturb each other** when both are tied to the same ground: a current flows through the water from one to the other and shifts both readings. Here only the pH probe's reference is held at a fixed voltage. The ORP probe's reference is just *measured*, so hardly any current can flow between them.

**That gives a check for free.** Both probes have the same kind of reference inside, so in the same water the two should agree. If they are more than 60 mV apart, one of them is clogged, dry or used up. The sensor then reports a fault and leaves out both readings.

**Conductivity** is measured last, with a square wave of about 2000 swings a second for less than a tenth of a second. Two capacitors keep any direct current out of the water, which would eat the probe and upset the others. The value is given for 25 °C, as is usual: water conducts about 2% more for each degree.

**Temperature** comes from its own small probe. pH and conductivity need it, so without it neither is reported.

### ORP is not chlorine

ORP says how strongly the water oxidises, in millivolts. Chlorine raises it, but so do other things, and at the same amount of chlorine it falls when the pH goes up or when the pool has stabiliser (cyanuric acid). So **no ORP figure can be turned into mg/l of chlorine**. Use it to see that something has changed, and then measure chlorine with a test kit.

### What it cannot notice

- **A cracked pH glass** often gives about the same voltage in every liquid, which looks like a believable pH near 7. Only the second buffer shows it: that calibration is then refused. Check the probe in two buffers every month.
- **An unplugged pH probe** can give any number, steady or not.
- **A dirty probe** reads slowly and wrong, without a fault.
- **One probe out of the water** while the others are in it. A dry conductivity probe is noticed, and a dry pH or ORP probe only sometimes.

## Choosing the probes

| Probe | What to look for |
|---|---|
| **pH** | Combined glass probe with a BNC plug, 0 to 14, without a built-in amplifier. For months in water take an **industrial one with a 3/4" thread and a double junction**. Cheap laboratory ones with a blue cap are for short tests |
| **Conductivity** | Two-electrode probe with a **cell constant of K = 1**, BNC plug. Range here about 20 to 10,000 µS/cm. Not for sea water, which has about 50,000 |
| **ORP** | Combined platinum probe with a BNC plug, with the **same kind of reference as the pH probe** (Ag/AgCl). Can be left out |
| **Temperature** | Thermistor 10 kΩ at 25 °C, B = 3950, in a waterproof steel or plastic sleeve, 2 wires, cable 3 to 5 mm thick |

Keep the pH and ORP cables to 5 m at most, and do not lengthen them: the signal is so weak that every damp joint spoils it.

**Water for food, fish or people:** check that the probe's makers allow it. A pH probe is made of glass and holds salt solution.

## Parts and cost

Without the three plug-in probes it costs about **₹3,400**. The probes decide the rest: with pH and conductivity probes about **₹6,700** in all, and with ORP too about ₹13,000. A good industrial pH probe adds about ₹5,000.

We found the prices in December 2026 through a web search, and **we could not open most of the shops' pages**. Prices are before delivery. Check price and stock before you order. Those marked "est." are our estimates. The [receiver](https://github.com/boodskap/lora-receiver#parts-and-cost) costs about ₹3,100 and serves many sensors.

| Part | Qty | About ₹ |
|---|---|---|
| **Electronics** | | **2,650** |
| Seeed XIAO nRF52840 with Wio-SX1262 kit, antenna included ([Robocraze](https://robocraze.com/products/seeed-studio-xiao-nrf52840-module-wio-sx1262-kit-for-meshtastic)) | 1 | 1,519 |
| LiPo cell 503035, 3.7 V 500 mAh, with protection board (price of a similar cell) | 1 | 299 |
| JST plug and socket with wires, 2-pin ([Probots](https://probots.co.in/jst-sm-2-pin-connector-pair-15cm-wire.html)) | 1 | 39 |
| Solar panel, 5 V 60 mA, 68 × 37 mm ([iFuture](https://ifuturetech.org/product/0-3w-5v-60ma-solar-panel-with-wire/)) | 1 | 75 |
| KSD9700 heat switch, 40 °C, normally closed ([iFuture](https://ifuturetech.org/product/ksd9700-250v-5a-plastic-thermostatic-temperature-switch-nc-40-c/)) | 1 | 25 |
| 1N5819 Schottky diode ([Quartz Components](https://quartzcomponents.com/products/1n5819-shottky-barrier-diode)) | 1 | 3 |
| 1N4733A zener diode, 5.1 V 1 W ([pack of 5](https://www.electroncomponents.com/5V1-Zener-Diode-1W-IN4733)) | 1 | 15 |
| ADS1115 converter board, 16 bits ([Robocraze](https://robocraze.com/products/16-bit-i2c-4-channel-ads1115-module)) | 2 | 298 |
| MCP6044-I/P, four amplifiers, DIP-14. We found no Indian price | 1 | 200 (est.) |
| 74HC14 in DIP-14 | 1 | 15 (est.) |
| BAV199 double diode, SOT-23. **Not BAV99**, which leaks far more | 5 | 40 (est.) |
| Resistors 1 kΩ 0.1%, 4.7 kΩ (4), 10 kΩ, 100 kΩ (4), 1 MΩ (2), 10 MΩ; ceramic capacitors 10 µF 10 V X7R (2), 100 nF (8); piece of perforated board | | 120 (est.) |
| **Sockets and cables** | | **250** |
| BNC socket for a panel, 50 Ω, with nut and solder tag, thread about 9.5 mm | 3 | 120 (est.) |
| PG7 nylon cable gland with its nut, for 3 to 6.5 mm | 1 | 12 (est.) |
| Temperature probe, 10 kΩ, B 3950, 2 to 3 m | 1 | 120 (est.) |
| **Printing and assembly** | | **500 (est.)** |
| ASA filament, about 200 g; small screws as below; silicone, silicone grease, self-amalgamating tape, foam tape and soft foam that do not conduct, thin wire, heat-shrink, two outdoor cable ties up to 7.5 mm wide | | 500 |
| **Probes and liquids** | | |
| pH probe, laboratory type with BNC (Labsoul, seen at Moglix). An industrial one with a 3/4" thread was ₹5,900 (Microset MS PH 02, TradeIndia) | 1 | 844 |
| Conductivity probe, K = 1, BNC (Rasayan, seen at Moglix). There is an industrial one with a 5 m cable, price on request ([Rakiro](https://www.rakiro.net/docs/tds/AMECNIG.pdf)) | 1 | 1,832 |
| ORP probe, BNC (Lab Junction LJ-118, seen at Industrybuying). Optional | 1 | 6,299 |
| Buffers pH 4 and pH 7 (6.86), conductivity standard 1413 µS/cm, storage solution (3 M KCl); ORP standard if you have that probe | | 600 (est.) |

**Screws**, all stainless steel:

| Screw | Qty | For |
|---|---|---|
| **M2.5 × 14 mm** pan head | 3 | Tray to base. Do not use 10 mm here: they barely grip, and the boards could shift onto the battery |
| M2.5 × 10 mm pan head | 4 | Hood |
| M2.5 × 12 mm countersunk, with plain nuts | 4 | Sunshade to hood |
| **M2.5 × 20 mm** pan head | 4 | Shelf to base, from below. Longer ones can come through beside the battery |

## Printing

The STL files in [`hardware/stl`](hardware/stl) are already turned the right way up, and by our check none needs supports. [The 3MF file](hardware/printed_parts_plates.3mf) holds everything, with the settings below. [The STEP file](hardware/water_chemistry.step) is there for changes in CAD, and [`hardware/source`](hardware/source) has the design in text form.

| File | Copies | Walls, infill | |
|---|---|---|---|
| `shelf_mount` | 1 | **6, 50%** | Carries the case, the three sockets and the gland. For an upright pole of 15 to 34 mm, or a wall. Prints upside down. **Its socket holes are 9.8 mm: measure your sockets' thread first** |
| `base`, `sunshade` | 1 each | 4, 30% | The solar case, shared with other sensors. This base has a 10 mm cable hole, so do not take one from another sensor |
| `hood` | 1 | 4, 20% | |
| `tray` | 1 | 3, 40% | |
| `spacer_print_4` | 4 | solid | |
| `wire_sleeve` | 1 | solid | |

Use a 0.4 mm nozzle, 0.2 mm layers and ASA, which stands the sun. Do not print the shelf with fewer walls or less infill, and do not use one whose layers come apart. **Do not replace the shelf by a metal plate:** the three sockets' shells would touch each other, and all readings would be wrong.

## Wiring

There are two ways to build it: wire it by hand as shown here, or use the [circuit board](#circuit-board). **We recommend the board.** The hand wiring is good for a trial on the table and barely fits into the case. The diagram is also in [a PDF](docs/wiring_diagram.pdf) for printing.

![Wiring diagram with every part named](docs/images/wiring.png)

### First cut the D0 pin

Do this **before you join the XIAO and the radio board**. By Seeed's board files, the radio board has a 10 kΩ resistor from D0 to 3V3 and a button from D0 to GND. They would spoil the reading.

1. Hold the XIAO with its USB socket at the top. D0 is the first pin on the left. Cut that one pin flush with its black strip, so that it cannot enter the radio board. If the strip is not soldered yet, pull that pin out of it instead.
2. Solder the battery socket's lead to the BAT pads under the XIAO, because the radio board will cover them. Solder a wire to D0 on the XIAO itself.
3. Join the two boards. With no battery, no USB and nothing else on the D0 wire, measure between D0 and 3V3. **The meter must not show about 10 kΩ.** If it does, the pin still touches.

If the pin is not cut, the sensor should report `sensor_fault` and no conductivity. We checked that by calculation only.

### Connections

Points with the same name are joined.

| From | To |
|---|---|
| Panel + | Heat switch, first leg |
| Heat switch, second leg | 1N5819, plain end, and 1N4733A zener, striped end |
| 1N5819, striped end | XIAO 5V |
| 1N4733A plain end, and panel − | GND |
| Battery + and −, through the plug | XIAO BAT+ and BAT− pads |
| D6 | SDA of both ADS1115 boards |
| D7 | SCL of both ADS1115 boards, and 74HC14 pin 1 |
| **Half supply** | |
| 3V3 | 1 MΩ, HALF, 1 MΩ, GND in a row, with 100 nF from HALF to GND |
| HALF | MCP6044 pin 3 |
| MCP6044 pins 1 and 2 | BIAS |
| **pH** | |
| pH socket, core | 100 kΩ, then MCP6044 pin 5 |
| pH socket, shell | 10 kΩ, then BIAS |
| MCP6044 pins 6 and 7 | 4.7 kΩ, then A0 of the first ADS1115 |
| BIAS | 4.7 kΩ, then its A1 |
| **ORP** | |
| ORP socket, core | 100 kΩ, then MCP6044 pin 10 |
| ORP socket, shell | 100 kΩ, then MCP6044 pin 12 |
| ORP socket, shell | 10 MΩ, then BIAS |
| MCP6044 pins 8 and 9 | 4.7 kΩ, then A2 of the first ADS1115 |
| MCP6044 pins 13 and 14 | 4.7 kΩ, then its A3 |
| A0, A1, A2 and A3 of the first ADS1115 | 100 nF each, then GND |
| **Temperature** | |
| A0 of the second ADS1115 | 100 kΩ to 3V3, 100 nF to GND, and the probe's first wire |
| Probe's second wire | GND |
| A1 of the second ADS1115 | 3V3 |
| **Conductivity** | |
| 74HC14 pin 2 | 1 kΩ 0.1%, then the point EC |
| EC | The wire on D0, and through 10 µF to the conductivity socket's core |
| Conductivity socket, shell | 10 µF, then GND |
| 74HC14 pins 3, 5, 9, 11 and 13 | GND |
| **Supply** | |
| ADDR of the first ADS1115 | GND |
| ADDR of the second ADS1115 | 3V3 |
| MCP6044 pin 4, 74HC14 pin 14, VDD of both ADS1115 boards | 3V3 |
| MCP6044 pin 11, 74HC14 pin 7, GND of both ADS1115 boards | GND |
| 100 nF, two of them | Between pins 4 and 11 of the MCP6044, and pins 14 and 7 of the 74HC14 |
| BAV199, five of them: leg 1 to GND, leg 2 to 3V3 | Leg 3 to the pH shell, the ORP core, the ORP shell, A0 of the second ADS1115, and EC |

**The pH core has no protecting diode,** because even a BAV199 leaks too much for it. Touch your other hand to the shell before you touch the plug's middle pin.

**Keep the three shells apart** from each other, from GND and from any metal. Each is a different point.

**Cleanliness decides whether pH works.** A finger mark or flux between the pH core and its neighbours is already an error. Run that wire through the air, straight to the 100 kΩ resistor and the chip's pin 5. Wash the area with isopropyl alcohol, let it dry, and do not touch it again.

> [!CAUTION]
> **Never let 5 V or the battery touch the probe side.** The chips stand 3.3 V only. Cover every joint with heat-shrink.

The radio board uses D1 to D5 and D8 to D10, so leave those free.

## Circuit board

The pictures of the board are [further up, beside the other pictures of the product](#how-it-fits-together).

The board replaces the wiring above. The radio boards are the same bought ones, and the program does not change. The pictures of the radio boards are simplified.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it. This is version 0.1.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/water_chemistry_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

**What is different from the hand wiring**

- The two ADS1115 are bare chips on the board, and the inverter is a small 74LVC1G14.
- The D0 pin does not have to be cut, because D0 is not joined to the LoRa board here.
- A transistor (AO3401A) is meant to keep a reversed battery away from the XIAO. Still check the polarity with a meter.
- The conductivity and temperature lines have a USBLC6-2SC6 for protection. It is meant for static, not for lightning.
- The battery, panel and heat switch have plugs of their own size or number of pins.

**Files**, all in [`hardware/pcb`](hardware/pcb):

| File | For |
|---|---|
| `water_chemistry.kicad_pro`, `.kicad_sch`, `.kicad_pcb` | Editing in KiCad 9 |
| [`fabrication/water_chemistry_gerbers.zip`](hardware/pcb/fabrication/water_chemistry_gerbers.zip) | The board maker |
| [`water_chemistry_parts_list.csv`](hardware/pcb/fabrication/water_chemistry_parts_list.csv), [`water_chemistry_placement.csv`](hardware/pcb/fabrication/water_chemistry_placement.csv) | Assembly. Whoever orders fills in the shop's part numbers and looks at each part's direction in the maker's preview |
| [`water_chemistry_schematic.pdf`](hardware/pcb/fabrication/water_chemistry_schematic.pdf), [`water_chemistry_assembly_drawing.pdf`](hardware/pcb/fabrication/water_chemistry_assembly_drawing.pdf) | Reviewing and building |
| `water_chemistry.step` | The board in 3D |
| `board.py`, `fit.json` | How the board was made and checked against the case |

**To order:** 2 layers, 1.6 mm thick, lead-free finish. The maker can fit the small parts. The plugs and the two radio boards are soldered by hand. **Ask for the board to be washed after soldering,** and say that flux residue spoils the pH input.

**Connections:**

| Mark | Type | For |
|---|---|---|
| J1 BATTERY | JST PH, 2 pins | The battery. Its + and − are printed beside it |
| J2 SOLAR | JST XH, 2 pins | The panel |
| J3 HEAT SW | JST XH, 3 pins | The heat switch, on the two outer pins |
| J4 pH, J5 ORP, J7 COND | Two holes each | The sockets' wires. **The square hole is the core,** the round one the shell |
| J6 TEMP | Two holes | The temperature probe, either way round |

**Putting it together**

1. Solder the small parts, or have the board maker do it, then the three plugs.
2. **Wash the board** with isopropyl alcohol and a soft brush, above all round J4, R4 and U3, and let it dry. Do not touch that corner again.
3. Solder a short stiff wire to each BAT pad under the XIAO, standing straight down. Plus and minus are marked on the XIAO and on the board. Put the XIAO on with the wires through the two inner holes. Check that they touch nothing else, solder the 14 pins and then the two wires, and cut them to 2 mm or less.
4. Solder two 1 × 7 pin rows for the LoRa board, and plug it on **face down, with its button at the end marked BUTTON**. The wrong way round puts the supply on the wrong pins. Fit the antenna.
5. Check with a meter that BAT+ and GND, 3V3 and GND, and 5V and GND are not joined.
6. Power it by USB first, without the battery, and load the program. Then unplug the USB, check the battery's polarity with a meter, and plug the battery in.

**In the case:** use no screws for the board, because the battery is right below. The tray's cable tie slots cannot hold it either: use tape and a foam pad.

1. **Cut every pin and wire end under the board to 2 mm or less.** Put insulating tape over the heads of the tray's three steel screws. Two of them lie right under the board, and a long pin that touches one could cause a short.
2. Lay the board on the tray on 2.5 mm thick foam tape that does not conduct. The wires come up through the opening in the corner that the board leaves free.
3. Stick a pad of soft foam that does not conduct, about 10 × 12 mm and 7 mm thick, on the flat top of the LoRa board. It goes between the two rows of pin tips, at the end away from the button. In our 3D model the gap from there to the hood's roof is 5.7 mm. Measure yours, and take foam that is 1 to 1.5 mm thicker than your gap.
4. Close the hood. It should touch the pad lightly and so keep the board down. If you have to press the hood to close it, the pad is too thick.

## Loading the firmware

The program loads from the Arduino IDE over USB-C. **On a hand-wired unit, cut the [D0 pin](#first-cut-the-d0-pin) before you join the boards. Always fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0**.
3. **No ORP probe, or no pH probe? Set `HAS_ORP`, `HAS_PH` or `HAS_CONDUCTIVITY` to `false`** in [`config.h`](firmware/water_chemistry/config.h). Otherwise the sensor reports a fault for ever, or a number that means nothing.
4. Open `firmware/water_chemistry`, choose **Seeed XIAO nRF52840**, and upload. If the port does not appear, press the reset button twice quickly. Do that too when the solar panel is plugged in: to save power the sensor turns its USB part off in the sun, and looks for a computer only every ten minutes. Or unplug the panel first.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

A green light on the XIAO blinks once when it starts. Five red blinks mean that the radio was not found.

## Assembly

On a hand-wired unit, first [cut the D0 pin](#first-cut-the-d0-pin). Load the firmware. **Do all of this on a table, with no probe in water.** Finish all soldering before the battery goes into the case. If the battery's plug is the wrong way round for yours, change it **one wire at a time**, so that the two bare ends can never touch.

**Sockets, shelf and base**

1. Solder a 120 mm wire to the middle pin and one to the solder tag of each BNC socket. Use **thin wire with PTFE or silicone insulation** for the pH core. Cover the joints with heat-shrink, and mark each pair: pH, ORP, COND.
2. Seen from the front, with the wall behind the shelf: **ORP is on the left, pH in the middle and conductivity on the right.** Push the sockets through the shelf from below, with the nut and solder tag in the round room on top, and tighten them. Mark the names beside them with a paint pen. No socket's metal may touch another's.
3. Put the PG7 gland through the hole behind them from below, with its nut on top. Push the temperature probe's cable up through it, 120 mm long above the nut, and tighten the cap. The cable must not slip when you pull it by hand.
4. Lay the wires in the shallow ways on top of the shelf and lead them all up through the hole in the base. Screw the shelf to the base from below with four **M2.5 × 20 mm** screws, snug and no further. No wire may be pinched.

**Case**

5. Tape the battery to the base with the heat switch touching it. Screw the tray over them with **three M2.5 × 14 mm** screws, and lead the wires up through its corner opening. No wire may be pinched, or lie across the battery.
6. Solder the wires to the board: core to the square hole. Keep the two pH wires short and away from the others. **The battery stays unplugged.**
7. Lay the circuit board on the tray [as described above](#circuit-board). For a hand-wired unit, lay the boards side by side on 2.5 mm foam tape that does not conduct, and hold them down with soft foam that is 1 to 1.5 mm thicker than the gap to the hood's roof. Do not put cable ties round the tray.
8. Stick the LoRa antenna flat inside the hood's long wall.
9. Screw the sunshade to the hood through the four spacers with the M2.5 × 12 mm screws and nuts. Bond in the panel, and seal its edge, the wire sleeve, the screws and the cables' hole in the base with **neutral-cure** silicone. The kind that smells of vinegar makes metal rust and spoils the pH input. Let it dry for a day.
10. Put a small bag of silica gel in the case, where it touches no joint. Damp is the pH input's worst enemy.
11. Check the battery's + and − with a meter, plug it in, and close the hood with four M2.5 × 10 mm screws.
12. **Check the pH input without a probe.** Put a short piece of wire between the core and the shell of the pH socket. The sensor should report a pH between 6.8 and 7.2 with the first settings, if the temperature probe is in place. If you fitted an ORP probe, it has to stand in a cup of tap water with nothing else, and `sensor_fault` may then be yes.

## Fitting it

1. Choose a place where the sun reaches the panel and that you can reach safely, because you come back every month. **Water can kill:** at a tank, pond or pit never work alone, stay behind a railing or wear a life jacket, and never climb into a tank or pit. Gas in a closed pit kills without a warning.
2. Strap the shelf to an upright pole of 15 to 34 mm with two outdoor cable ties, or put four 4 mm **pan head** screws with wall plugs into a wall. Countersunk heads can split the print. Do not hang it where it could fall on somebody. Never drill where cables or pipes may be hidden.
3. **Hold the probes in a pipe, not by their cables.** Hang a PVC pipe into the water, open at the bottom and with holes along its lower part, and tie it to the railing or the wall. Screw industrial probes into the bottom end of such a pipe, so that the cable end of the probe stays dry inside. Tie the others into the pipe with their tips free. The pipe also keeps fish, stones and hands away from the glass.
4. Keep the tips **under water at the lowest level**, at least 5 cm apart, off the bottom, and out of strong flow, bubbles and direct sun. The glass bulb must always point down.
5. The temperature probe goes beside the pH probe.
6. **The plugs are not waterproof.** Dry both halves, plug them in, wrap the joint in self-amalgamating tape from the cable up to the socket, and let every cable hang in a loop below it, so that rain drips off. The plugs must never be under water.
7. Tie the cables to the pole 10 cm below the shelf, so that a tug does not reach the sockets.
8. Keep them away from mains cables and motor cables. **A pump that leaks current into the water is dangerous to people** and spoils the readings. If the readings jump when a pump starts, have an electrician check it.
9. Is it over a fish tank or food water? A broken pH bulb leaves thin glass in the water. Use a probe with a guard, or measure in a small side tank whose water is thrown away.

## Setting it up

1. Set up the [LoRa Receiver](https://github.com/boodskap/lora-receiver) with its **current firmware**: versions from before 26 December 2026 do not know this product. The sensor gets its own card on the receiver's web page.
2. Open the card's settings and give it a name.
3. [Calibrate it](#calibrating). Before that, pH can be wrong by half a step or more.

| Setting | At first | What it does |
|---|---|---|
| `period_s` | 900 | Seconds between reports |
| `calibrate_ph` | 0 | The pH probe is in a buffer of this value **× 100**: 686 for pH 6.86 |
| `calibrate_us_cm` | 0 | The conductivity probe is in a liquid of this many µS/cm at 25 °C |
| `calibrate_orp_mv` | 0 | The ORP probe is in a liquid of this many mV |

It reports:

| Name | Meaning |
|---|---|
| `ph` | Corrected for what temperature does to the probe |
| `conductivity_us_cm` | In µS/cm, turned into the value at 25 °C |
| `orp_mv` | Against the probe's own reference, usually Ag/AgCl. Not turned into the hydrogen scale |
| `temperature_c` | Of the water |
| `sensor_fault` | A probe is not believable or not steady, the temperature probe is broken, the two references disagree, the D0 pin was not cut, or the last calibration was refused. A reading that is not believable is left out |
| `battery_mv`, `charging`, `battery_low` | Its battery |

### Settings over USB

**Take the probes out of the tank first.** A computer joins the sensor to the mains earth, and through the water perhaps to other equipment. Probes in a plastic cup are fine. Connect it by USB and open the Arduino IDE's Serial Monitor at any speed, with line ending "New Line". Type `help` for the commands and `show` for the settings, for example `set calibrate_ph 686`. Close the Serial Monitor and the sensor starts again with them. After 15 minutes it starts again by itself. Settings that were answered with OK are kept.

## Calibrating

**When:** before the first use, then **pH once a month** (every week in dirty water), conductivity every three months, ORP every month. Always after you change a probe.

**You need** fresh buffers of pH 7 (6.86 or 7.00) and pH 4 (4.01), the 1413 µS/cm liquid, clean plastic cups, distilled water, soft paper, gloves and eye protection. Never pour used liquid back into the bottle. Some ORP liquids contain cyanide compounds or acid: **read the label, never mix them with acid or bleach, and do not pour them into the drain, the pond or the tank.**

**How each step works.** A calibration acts **once**, when its number changes to something other than 0. The easiest way is over USB. With the receiver, the sensor fetches the new number at its next report and measures again about ten seconds later. So leave the probe in the cup until a report after that. To hurry, set `period_s` to 60 first, and back to 900 at the end.

**pH**

1. Take the probe out, rinse it with distilled water and dab it dry. Do not rub the glass.
2. Put it into the **pH 7 buffer first, together with the temperature probe**. If you have an ORP probe, put it into the same cup, because the check between the two needs it. Wait 5 minutes.
3. Set `calibrate_ph` to 686 (or 700, as your bottle says at the liquid's temperature). Wait for the reports: `ph` should show the buffer's value and `sensor_fault` should be no.
4. Rinse all probes, and put them into the **second buffer**, pH 4 for most water, or pH 9.18 if yours is alkaline. Wait 5 minutes.
5. Set `calibrate_ph` to 401 (or what the bottle says). Wait for the reports again.
6. Set `calibrate_ph` back to 0.

**Conductivity**

1. Rinse the probe, and swirl it in a little of the liquid that you then throw away.
2. Put it into fresh 1413 µS/cm liquid **together with the temperature probe**, with no other probe in the cup, 2 cm away from the walls. Knock off air bubbles. Wait 5 minutes.
3. Set `calibrate_us_cm` to **1413**, the value at 25 °C, even if the liquid is warmer or colder.
4. Wait for the reports, then set it back to 0.

**ORP**

1. Put the ORP probe into its liquid and wait 10 minutes. The pH probe stays in water or buffer in another cup.
2. Set `calibrate_orp_mv` to the value on the bottle **for your kind of reference** and temperature.
3. Wait for the reports, then set it back to 0. With the two probes in different cups `sensor_fault` can be yes, and `ph` and `orp_mv` can be missing. That ends when both are in the same water.

**Refused?** Then `sensor_fault` stays yes, and **the last good calibration stays in use**. Set the number to 0 to clear it, find the reason, and try again. It is refused when:

| Calibration | Refused when |
|---|---|
| pH 7 buffer | The probe is more than 60 mV off, or not steady |
| Second pH buffer | It is less than 2 steps away from the first, or the probe gives less than 85% or more than 105% of the right voltage. **Then the probe is worn out, cracked or dirty.** |
| Conductivity | The probe does not come out as K = 0.6 to 1.6, or is dry |
| ORP | The probe is more than 60 mV off, or not steady |
| pH and conductivity | The temperature probe does not work |

To use the same number again, set it to 0 first and wait for one report. The calibration is kept on the sensor, also without a battery.

## Looking after the probes

**Probes wear out.** These are usual figures, not ours. Your probe's maker knows better.

| Probe | Lasts about | Every month | Never |
|---|---|---|---|
| **pH** | 1 to 2 years in clean water, a few months in effluent or hot water | Rinse, check in two buffers | Let it dry out, store it in distilled water, wipe the glass hard, or let it freeze |
| **ORP** | 1 to 2 years | Wipe the platinum with soft wet paper | Let it dry out |
| **Conductivity** | Several years | Brush off slime and scale | Scratch the electrodes |
| **Temperature** | Several years | Look for damage to the cable | |

- **Out of the water,** put pH and ORP probes into their caps with storage solution (3 M potassium chloride). If one has dried out, leave it in that for a night. It may recover.
- **Slime:** wash with mild dish soap. **Scale:** a few minutes in white vinegar. Rinse well, then wait an hour in storage solution. **Never use vinegar or any acid together with bleach: it sets free poisonous chlorine gas.**
- **A slope that falls** from one calibration to the next is normal. Keep a spare probe once a second buffer has been refused.
- Take the probes out before a frost, and when the tank runs empty.

## Using a LoRaWAN gateway

You need a LoRaWAN gateway in range and a network server, such as The Things Stack or ChirpStack 4. The home receiver is not a LoRaWAN gateway. The firmware is set to India's IN865 band. For another country, change `LORAWAN_REGION` in `config.h`, and check that your antenna and the home receiver's frequency are allowed there.

1. Connect the sensor by USB as [above](#settings-over-usb) and type `show` to see its DevEUI. Register it on your network server as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4, and then type:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
2. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks. It gives the same names as the table above.
3. To pass readings on to Boodskap, follow the LoRaWAN steps in your Boodskap Space.

A sensor that has its keys can also be moved from the receiver's web page. If it cannot join in six tries, it comes back to the receiver by itself.

Settings can be changed with a downlink on port 1. The sensor takes it after its next report.

| JSON, with the formatter | Bytes | What it does |
|---|---|---|
| `{"period_minutes": 30}` | `00 01 90 1C` | Minutes between reports, 1 to 720 |
| `{"calibrate_ph": 686}` | `00 6B DC 0A` | The pH probe is in the pH 6.86 buffer |
| `{"calibrate_ph": 401}` | `00 6B A2 06` | The pH probe is in the pH 4.01 buffer |
| `{"calibrate_us_cm": 1413}` | `00 6C 8A 16` | The conductivity probe is in the 1413 µS/cm liquid |
| `{"calibrate_orp_mv": 468}` | `00 6D A8 07` | The ORP probe is in a 468 mV liquid |
| `{"link": "receiver"}` | `02` | Go back to the receiver |

The sensor keeps within 30 seconds of sending a day, which is The Things Network's fair use limit. On a slow link it therefore reports less often than you asked. **Calibrate over USB or with the home receiver:** over LoRaWAN every step can take long, and the probe has to stay in the cup all that time.

## Battery life

**These are estimates. Nothing has been measured.** A 500 mAh cell **without any sun**, reporting every 15 minutes to the receiver, should last about **2 months**. We calculate 5 to 7 mAh a day: 4 to 5 for sleeping and sending, 0.7 for the temperature probe's resistor, and up to 1 for measuring, which takes about 8 seconds each time. That assumes that the [D0 pin is cut](#first-cut-the-d0-pin).

In direct sun the panel should refill a day's use within an hour. In deep shade it may not keep up, so look at `battery_mv` in the first weeks. LoRaWAN over a long distance uses more, and so does reporting every minute: take the 60 seconds back after calibrating.

Below 3.55 V it reports only once an hour. Below 3.3 V it stops measuring and **sends nothing** until the sun has charged it. So look into it when the receiver has not heard from it for a while. The heat switch stops charging by the sun above 40 °C, but not charging by USB.

## Limits and cautions

- **Not a safety device and not a drinking water test:** see [the top of this page](#water-chemistry-sensor).
- **Accuracy.** With good probes and fresh calibration we expect about ±0.1 to 0.2 pH, ±5% for conductivity up to 5,000 µS/cm (less exact above), ±20 mV for ORP and ±1 °C. **None of this has been measured.** Dirt and age change it more than the electronics do.
- **Very pure water** (below about 50 µS/cm, such as reverse osmosis or rain water): pH readings wander, with any probe of this kind. Special probes exist for that.
- **Sea water and brine** conduct too well for this circuit and probe. Above 20,000 µS/cm it reports a fault.
- **Damp in the case** makes pH wrong before anything else shows. Seal it well, and renew the silica gel with each calibration.
- **Heat.** The amplifier's input current rises with heat. The maker gives a typical value at 25 °C, and we could not confirm the one for a hot case. pH may drift on hot afternoons.
- **Slow.** It sees one moment every 15 minutes. A short spill passes unseen.
- **Lightning.** The protection is meant for static only. A strike nearby can destroy the sensor.
- **Rain.** The case sheds rain but is not sealed, and the BNC plugs are not waterproof without the tape. No test for its rating was made.
- **Strength is only simulated,** for the shelf printed in ASA at 60 °C with the settings above, and for brief loads. Our goal was an estimated margin of 2. A push of 100 N (about 10 kg) down, sideways or outwards at the top of the case gave 5.2, 2.2 and 2.4 on a wall, and 2.3 to 3.9 strapped to a pole. A sudden tug of 200 N on the front probe's cable gave **2.1, just above the goal**. No print was tested, and one with badly bonded layers can break at about 60 to 70% of the load itself, so do not count on the margin. Screws, plugs, ties, sockets and the case were left out. Do not lean on it or use it as a handle.
- **Battery.** Do not use a swollen, dented or unprotected cell.
- **Privacy.** Readings to the receiver are signed, so they cannot be forged without your key, but anybody in range can read them. LoRaWAN encrypts them.
- **Radio rules.** The link to the receiver uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. Other countries have other rules.

## Packaging

![The open box from above, with the water chemistry sensor and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 240 x 225 x 135 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## To make this a product

This design is free to take and improve. What we would do next:

**Test what is untested**

- pH in buffers 4, 7 and 9 from 5 to 45 °C against a laboratory meter, then a month in a real tank. The input's leakage in a hot, damp case.
- All probes in one tank, each plugged in and out while the others are read. A second unit and a leaking pump in the same water.
- Conductivity against standards from 84 to 12,880 µS/cm, and with 5 m of cable.
- How probes age: when does the check between the two references notice it, and does it give false faults?
- The shelf, printed, loaded until it breaks, and after a year in the sun. Rain on the plugs.

**Improve**

- Put the amplifier into the probe's plug or head, so that long cables and damp joints do no harm.
- Use waterproof plugs, such as M12 or VP, and mould the case with a seal (IP67).
- Measure the pH glass's resistance, so that a cracked bulb or a missing probe is noticed at once.
- Use four-electrode or inductive conductivity probes for dirty and salty water. Send the slope and the date of the last calibration with the readings.
- Add dissolved oxygen, turbidity and free chlorine, each with its own probe, and a wiper or air jet that keeps the probes clean.
- Make one board with its own certified radio module, in place of the carrier board and the two bought ones. Give every unit its own radio key at the factory.

**Standards and approvals to look at** (a starting point: we have not checked the design against them)

| Subject | Where to look |
|---|---|
| How water is tested | IS 3025 (several parts) in India, ISO 10523 for pH, ISO 7888 for conductivity, APHA Standard Methods |
| Drinking water limits | IS 10500, WHO guidelines. They need a laboratory |
| Effluent | The Central and State Pollution Control Boards' rules for online monitoring, which ask for approved analysers |
| Parts in drinking or food water | NSF/ANSI/CAN 61, IS 10146 and similar for the plastics |
| Buffers | Traceable to national standards, for example through an NABL accredited laboratory |
| Safety of measuring equipment, EMC | IEC 61010-1, IEC 61326-1, EN 301 489 |
| Water and dust | IEC 60529 (IP rating) |
| Radio | Equipment type approval from the WPC wing in India, EN 300 220 in Europe, FCC Part 15 in the USA, which uses another band |
| Battery | IS 16046 / IEC 62133-2 and India's BIS registration, UN 38.3 for transport |
| Materials and waste | RoHS, India's e-waste and battery waste rules |
| Connected products | IEC 62443 for plants, ETSI EN 303 645, LoRaWAN certification by the LoRa Alliance |

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/water_chemistry`](firmware/water_chemistry) | The program. `water_chemistry.ino` and `chem_math.h` are about the probes. `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF and STEP files, the source of the 3D model, and the [circuit board](hardware/pcb) |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib), which has an MIT license too.
