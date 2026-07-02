# 📶 Link Budget (first-order estimate)

A rough budget for the target ~10 km line-of-sight link. **These are design
targets** — the field campaign (in progress) will replace them with measured
numbers.

## Parameters

| Parameter | Value |
|-----------|-------|
| TX power (PA_BOOST) | +20 dBm |
| TX antenna gain | +2 dBi (whip) |
| RX antenna gain | +2 dBi (whip) |
| Cable / connector loss (both ends) | −2 dB |
| SX1276 sensitivity @ SF12, BW 125 kHz | −137 dBm |

## Free-space path loss

`FSPL(dB) = 20·log10(d_km) + 20·log10(f_MHz) + 32.44`

At 868 MHz, 10 km:

`FSPL = 20·log10(10) + 20·log10(868) + 32.44 ≈ 20 + 58.8 + 32.4 ≈ 111.2 dB`

## Margin

```
RX power = TX + Gtx + Grx − losses − FSPL
         = 20 + 2 + 2 − 2 − 111.2
         = −89.2 dBm

Link margin = RX power − sensitivity
            = −89.2 − (−137)
            ≈ +47.8 dB   (theoretical, ideal LOS)
```

A large paper margin — as expected, real-world fade, terrain, antenna
mismatch, and interference eat into it. That's exactly what the field
campaign will quantify.

> **Status:** bench link confirmed at short range. Long-range field
> measurements pending — see [`../ROADMAP.md`](../ROADMAP.md).
