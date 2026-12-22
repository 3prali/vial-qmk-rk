# Royal Kludge R65 Tri-Mode (ISO)

* **Supported Hardware:** Royal Kludge R65 Tri-Mode (ISO, WB32FQ95)
* **Hardware Availability:** [Royal Kludge](http://www.rkgaming.com)
* **Based on:** `rk/r65/iso` from `qmk_firmware_rk` and the `r65` Vial port

## Firmware Options

1. **Default:**

       make rk/r65/iso:default

2. **Vial + VialRGB:**

       make rk/r65/iso:vial

3. **Vial + VialRGB with SOCD:**

       make rk/r65/iso:vial-socd

## Flashing

    make rk/r65/iso:vial:flash

To reset the board into bootloader mode:

* Hold the Reset switch on the PCB while connecting USB
* Hold Escape while connecting USB (also erases persistent settings)
* Press `Fn + Esc` on Layer 1 (or the mapped `QK_BOOT` key)

See the [build environment setup](https://docs.qmk.fm/#/getting_started_build_tools) and the [make instructions](https://docs.qmk.fm/#/getting_started_make_guide) for more information.
