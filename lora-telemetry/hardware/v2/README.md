# Hardware V2 ⬜ (in design)

The next revision, targeting a **field-ready** unit. Not yet fabricated.

## Planned changes over V1

| Change | Why |
|--------|-----|
| **4-layer stack-up** | Continuous RF ground plane under the front end |
| **RF shield can** | Isolate the radio from digital switching noise |
| **Onboard USB-UART** (CP2102) | Ground node plugs straight into a PC — no adapter |
| **Improved π-match footprint** | Faster tuning, better harmonic suppression |
| **Test points + castellations** | Easier bring-up and module reuse |

## Open questions

- Antenna: keep SMA, or offer a U.FL variant for embedded integration?
- Add a small SAW filter ahead of the LNA path?
- Connector pinout compatibility with V1 host header — keep or break?

Design starts once V1 firmware + field testing close out. Track in [`../../ROADMAP.md`](../../ROADMAP.md).
