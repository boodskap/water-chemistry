"""Water chemistry sensor board for the shared solar case. x and y are the case's own (middle of the base = 0, 0)."""
from boardkit import Board, run
# The whole tray, but for the corner where the wires come up
b = Board("water_chemistry", "Water chemistry sensor board", version="0.1", date="2026-12-26",
          outline=[(-33, -20, 4.5), (34, -20, 4.5), (34, 20, 4.5), (-17.9, 20), (-17.9, 9.8, 0), (-33, 9.8)],
          texts=[(n, x, 8.9 if n == "pH" else 8.65, dict(size=0.9)) for n, x in (("pH", -30.2), ("ORP", -21.7), ("TEMP", -14.0), ("COND", -6.0))]
                + [("SOLAR", -6.6, 19.3, dict(size=0.8)), ("SQUARE = CORE", 2.6, 8.65, dict(size=0.8))],
          notes=["Pins as in water_chemistry.ino: D6 SDA, D7 SCL, D0 the voltage at the conductivity probe.",
                 "While SDA stays high, SCL has no meaning for the chips, so it also gives the conductivity probe its square wave, through U6.",
                 "The pH input must stay clean and dry: 10 pA are already an error. Wash off all flux and coat it."])
# The radio boards' pins keep clear of the tray's steel screw heads at (31, 15.5) and (31, -15.5): don't move them outward
b.core(xiao=(19.4, 9.6), wio=(19.4, -9.0), rot=-90, d0="EC_NODE", d6="SDA", d7="SCL")
b.battery(plug=(-15.3, 14.0), fet=(13.0, 10.4), res=(13.2, 6.4))
b.solar(panel=(-7.8, 13.9), switch=(0.6, 13.9), zener=(15.8, -6.4), schottky=(19.4, -6.4), zener_rot=90, schottky_rot=90)
b.radio_caps(c10u=(27.6, -5.0), c100n=(23.7, -9.2), rot10=90)
SOT = "Package_TO_SOT_SMD:SOT-23"

E = "Conductivity, 2 kHz and never direct current"
b.wires("J7", 2, "COND", {1: "EC_A", 2: "EC_B"}, (-6.0, 6.6), 90, {}, E)
b.add("U6", "74xGxx:74LVC1G14", "Package_TO_SOT_SMD:SOT-23-5", "74LVC1G14", {1: None, 2: "SCL", 3: "GND", 4: "EC_DRIVE", 5: "+3V3"}, (5.6, -4.6), 0, "SN74LVC1G14DBVR", "Schmitt inverter, SOT-23-5", E)
b.cap("C12", "100nF", {1: "+3V3", 2: "GND"}, (5.6, -8.8), 0, block=E)
b.res("R16", "1k 0.1%", {1: "EC_DRIVE", 2: "EC_NODE"}, (5.6, -1.2), 0, block=E)
b.cap("C13", "10uF", {1: "EC_NODE", 2: "EC_A"}, (0.2, 3.4), 180, "1206", "X7R 10 V", E)
b.cap("C14", "10uF", {1: "EC_B", 2: "GND"}, (-5.2, 3.4), 180, "1206", "X7R 10 V", E)
b.add("U7", "Power_Protection:USBLC6-2SC6", "Package_TO_SOT_SMD:SOT-23-6", "USBLC6-2SC6", {1: "NTC", 6: "NTC", 2: "GND", 5: None, 3: "EC_NODE", 4: "EC_NODE"},
      (-1.4, -2.0), 0, "USBLC6-2SC6", "Surge protection for two lines, SOT-23-6", E)

A = "pH and ORP: four amplifiers that take next to no current"
b.wires("J4", 2, "pH", {1: "PH_GLASS", 2: "PH_REF"}, (-30.2, 6.6), 90, {}, A)
b.wires("J5", 2, "ORP", {1: "ORP_PT", 2: "ORP_REF"}, (-21.7, 6.6), 90, {}, A)
b.add("U3", "boodskap:MCP6044", "Package_SO:SOIC-14_3.9x8.7mm_P1.27mm", "MCP6044",
      {1: "BIAS", 2: "BIAS", 3: "HALF", 4: "+3V3", 5: "PH_HI", 6: "PH_BUF", 7: "PH_BUF", 8: "PT_BUF", 9: "PT_BUF", 10: "PT_HI", 11: "GND", 12: "REF_HI", 13: "REF_BUF", 14: "REF_BUF"},
      (-23.6, -2.95), 0, "MCP6044-I/SL", "Four op amps, 0.6 uA each, SOIC-14", A)
b.res("R2", "1M", {1: "+3V3", 2: "HALF"}, (-30.2, -6.8), 0, block=A)
b.res("R3", "1M", {1: "HALF", 2: "GND"}, (-30.2, -9.1), 180, block=A)
b.cap("C3", "100nF", {1: "HALF", 2: "GND"}, (-30.2, -11.4), 180, block=A)
b.cap("C4", "100nF", {1: "+3V3", 2: "GND"}, (-30.2, -1.4), 180, block=A)
# No surge diode at the glass: even a good one leaks too much. The resistor and the amplifier's own diodes have to do
b.res("R4", "100k", {1: "PH_GLASS", 2: "PH_HI"}, (-30.2, -4.1), 0, "1206", block=A)
b.res("R5", "10k", {1: "BIAS", 2: "PH_REF"}, (-25.95, 3.34), 90, block=A)
b.res("R6", "100k", {1: "ORP_PT", 2: "PT_HI"}, (-16.6, -4.1), 180, "1206", block=A)
b.res("R7", "100k", {1: "ORP_REF", 2: "REF_HI"}, (-16.6, -1.4), 180, "1206", block=A)
# Gives the ORP probe a level when it stands alone in a cup. Far too weak to matter next to the pH probe
b.res("R8", "10M", {1: "ORP_REF", 2: "BIAS"}, (-20.9, 3.6), 0, block=A)
for ref, net, at, rot in (("D3", "PH_REF", (-30.6, 2.1), 90), ("D4", "ORP_PT", (-11.6, -3.4), 0), ("D5", "ORP_REF", (-15.9, 2.9), 0)):
    b.add(ref, "Diode:BAV99", SOT, "BAV199", {1: "GND", 2: "+3V3", 3: net}, at, rot, "BAV199", "Double diode with very low leakage, SOT-23. Not a BAV99", A)

C = "16-bit converters"
for k, (n, out, x) in enumerate((("PH_BUF", "AIN_PH", -29.4), ("BIAS", "AIN_BIAS", -26.8), ("PT_BUF", "AIN_PT", -24.2), ("REF_BUF", "AIN_REF", -21.6))):
    b.res(f"R{9 + k}", "4.7k", {1: n, 2: out}, (x + 2.4, -13.4), -90, block=C)
    b.cap(f"C{5 + k}", "100nF", {1: out, 2: "GND"}, (x + 2.4, -17.0), -90, block=C)
MS = "Package_SO:TSSOP-10_3x3mm_P0.5mm"
b.add("U4", "Analog_ADC:ADS1115IDGS", MS, "ADS1115", {1: "GND", 2: None, 3: "GND", 4: "AIN_PH", 5: "AIN_BIAS", 6: "AIN_PT", 7: "AIN_REF", 8: "+3V3", 9: "SDA", 10: "SCL"},
      (-14.2, -14.6), 0, "ADS1115IDGSR", "16-bit converter, address 0x48, MSOP-10", C)
b.cap("C9", "100nF", {1: "+3V3", 2: "GND"}, (-14.6, -10.6), 0, block=C)
b.add("U5", "Analog_ADC:ADS1115IDGS", MS, "ADS1115", {1: "+3V3", 2: None, 3: "GND", 4: "NTC", 5: "+3V3", 6: None, 7: None, 8: "+3V3", 9: "SDA", 10: "SCL"},
      (-2.4, -14.6), 0, "ADS1115IDGSR", "16-bit converter, address 0x49, MSOP-10", C)
b.cap("C10", "100nF", {1: "+3V3", 2: "GND"}, (-2.4, -10.6), 0, block=C)
b.res("R13", "4.7k", {1: "+3V3", 2: "SDA"}, (4.0, -14.2), 90, block=C)
b.res("R14", "4.7k", {1: "+3V3", 2: "SCL"}, (6.4, -14.2), 90, block=C)

T = "Temperature"
b.wires("J6", 2, "TEMP", {1: "NTC", 2: "GND"}, (-14.0, 6.6), 90, {}, T)
b.res("R15", "100k", {1: "+3V3", 2: "NTC"}, (-8.6, -13.4), 90, block=T)
b.cap("C11", "100nF", {1: "NTC", 2: "GND"}, (-8.6, -17.2), 90, block=T)
run(b)
