# π Matching Network — Design Notes

Goal: transform the SX1276 PA_BOOST output impedance to a clean **50 Ω** at the
antenna port while suppressing harmonics.

## Topology

```
PA_BOOST ──┬── L1 ──┬── Cc ── ANT (50 Ω)
           C1       C2
           │        │
          GND      GND
```

- **C1 / C2** — shunt capacitors set the transformation ratio and act as a
  low-pass, attenuating the 2nd/3rd harmonics.
- **L1** — series inductor.
- **Cc** — DC block to the antenna.

## Method

1. Start from the SX1276 datasheet reference values for the band.
2. Sweep C1/L1/C2 in LTspice for return loss and harmonic rejection.
3. Fabricate with 0402 parts on V1.
4. **Verify on VNA** — adjust to center the match at the operating frequency.

## V1 result

- 50 Ω match confirmed on the bench VNA. ✅
- Values captured in the released BOM once the tuning is frozen.

## For V2

- Move to a 4-layer board so the RF ground reference is solid under the match.
- Re-optimise with a proper ground plane; consider adding a SAW filter.
