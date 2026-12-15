## **Context Summary for AI Agent: Driver Integration for vivo-y21l**

**Objective**  
Bring up the missing MIPI DSI display panel and I2C touchscreen on a Vivo Y21L (vivo-y21l, board: PD1309F\_EX) running postmarketOS with mainline Linux kernel 6.12.1-msm8916.

## ---

**Current Status**

> * **Operating System:** Boots successfully over USB networking/SSH; host name antman is fully responsive.  
> * **Hardware Status:** Screen is completely blank/black. Input subsystems show only physical buttons (pm8941\_pwrkey, pm8941\_resin, GPIO Buttons); touchscreen digitiser and display panel controller are completely absent.  
> * **The Root Cause:** The lk2nd secondary bootloader successfully probes the display and catches the downstream panel identifier: **qcom,mdss\_dsi\_nt35510s\_fwvga\_cmd\_tm** \[I\]. However, because this specific Novatek NT35510S configuration string is missing from the mainline kernel's device tree and compiled modules directory, the kernel skips initializing the msm DRM display subsystem and leaves the shared PMIC power lines (ldo12/ldo14) turned off, killing both display and touch.

## ---

**Completed Steps & Attempted Workarounds**

> * **Module Check:** Confirmed msm.ko.zst and panel-simple.ko.zst are compiled on-device, but msm8916-generated contains no Vivo-specific overrides.  
> * **Manual Module Loading:** Executed sudo modprobe msm, which brought up peripheral links like wcn36xx wireless but failed to trigger display bindings because it lacked hardware device parameters.  
> * **Boot Args Analysis:** Confirmed /proc/cmdline is completely clean of any automated lk2nd.panel= bypass commands.  
> * **Log Extraction:** Initiated fastboot oem log and fastboot get\_staged from the host machine (megatron-ultra) during a bootloader interception to isolate the precise hardware identifier string.  
> * **Decompilation:** Found the raw stock Android downstream panel configurations inside the user's local decompiled tree file: \~/Documents/PERSONAL/VivoY21L/extract-dtb/dtb/PD1309F\_EX.dts.

## ---

**What Failed**

> * Automatic hardware detection layers skipped the screen due to an unmapped panel configuration string.  
> * /sys/kernel/debug/lk2nd/log was unavailable inside the running distribution because the kernel debug file system wrapper was unmounted during basic boot.

## ---

**Next Potential Solutions**

## **1\. Extract Panel Timings and Commands**

Isolate the Novatek panel block from the stock .dts framework on the host machine to read power entries, reset GPIO pins, horizontal/vertical porch values, and the qcom,mdss-dsi-on-command initialization sequences:

sed \-n '/nt35510s\_fwvga\_cmd/,/^};/p' PD1309F\_EX.dts \> nt35510s\_extracted.dts

## **2\. Generate a Mainline DRM Driver via Automated Tooling**

Clone and pass the isolated .dts block directly into the community automation script to output a clean C-based display panel wrapper matching the postmarketOS structure:

git clone https://github.com  
python3 msm8916-panel-gen/msm8916-panel-gen.py nt35510s\_extracted.dts

## **3\. Patch the Existing Kernel Node Driver**

Modify the native upstream kernel file (drivers/gpu/drm/panel/panel-novatek-nt35510.c) by writing a new structural config block (nt35510\_vivo\_y21l) containing the extracted timing parameters, then map it to the Open Firmware match table using the device string qcom,mdss\_dsi\_nt35510s\_fwvga\_cmd\_tm.

## **4\. Identify Touchscreen Routing Dependencies**

Isolate the I2C peripheral addresses and interrupt profiles from the stock tree to safely bind the input driver once display power lines are active:

grep \-in \-C 15 "touch" PD1309F\_EX.dts  
