# OG Miraculous ✨ Tap-to-Switch Charm

A round screen charm that **switches designs every time you tap it**.

<p align="center">
  <img src="images/IMG_8475.jpg" width="300" alt="The charm showing the ladybug design">
  &nbsp;&nbsp;
  <img src="images/IMG_8474.jpg" width="300" alt="The charm after a tap, showing the cat paw design">
</p>
<p align="center"><i>Tap the screen to switch designs 🐞 → 🐾</i></p>

---

## 🛒 What you need

- **Waveshare ESP32-S3-Touch-LCD-1.46** (the round screen board)
- **A USB-C cable** that can send data (some cheap ones only charge)
- **A computer** (Mac or Windows)

---

## 🚀 Setup (about 15 minutes)

### 1. Download this project
Click the green **Code** button at the top of this page → **Download ZIP** → unzip it.

### 2. Install Arduino IDE
Download it from [arduino.cc/en/software](https://www.arduino.cc/en/software) and open it.

### 3. Install ESP32 version 3.1.1
**Tools → Board → Boards Manager…** → search **esp32** → pick **3.1.1** → **Install**

![Boards Manager](images/boards-manager.png)

> ⚠️ It has to be **3.1.1**. If Arduino ever asks to update, click **Later**.

### 4. Point Arduino at this folder
**Arduino IDE → Settings…** (Mac) or **File → Preferences** (Windows) → next to **Sketchbook location** click **Browse** → pick the folder you unzipped → **OK**.

Then **quit Arduino and open it again.**

> This is how Arduino finds the graphics library that's already included in this folder.

### 5. Open the project
**File → Open…** → open the **MiraculousCharm** folder → **MiraculousCharm.ino**

### 6. Plug in your board and pick these settings
Everything is in the **Tools** menu:

![Tools menu settings](images/tools-settings.png)

| Setting | Choose |
|---|---|
| **Board** | ESP32S3 Dev Module |
| **Port** | the one that says `usbmodem` (Mac) or `COM` (Windows) |
| **USB CDC On Boot** | Enabled |
| **Flash Size** | 16MB (128Mb) |
| **Partition Scheme** | 16M Flash (3MB APP/9.9MB FATFS) |
| **PSRAM** | OPI PSRAM |

### 7. Upload!
Click the **→** arrow at the top left.

![Upload button](images/upload-button.png)

The first time takes a few minutes. When it says **"Hard resetting…"**, you're done. **Tap the screen!** 🐞

---

## 😵 Something went wrong?

| If you see… | Do this |
|---|---|
| `lvgl.h: No such file` | Redo **Step 4**, and make sure you restarted Arduino |
| Lots of red errors | Check the ESP32 version is **3.1.1** (Step 3) |
| `Sketch too big` | Check **Flash Size** and **Partition Scheme** (Step 6) |
| Stuck on `Connecting……` | Hold the **BOOT** button on the board, tap **RESET**, then let go |
| No `usbmodem` / `COM` port | Try a different USB-C cable |

---

## 🔋 Make it wireless

Plug a **3.7V LiPo battery with an MX1.25 plug** into the back of the board. Make sure the **red wire goes to +**. Press **PWR** to turn it on and hold it to turn it off. Plugging in USB-C charges it.

---

<details>
<summary><b>🎨 Want to use your own designs? (click to open)</b></summary>

1. Make your picture round, **240 px wide**, with the background removed (Mac: right-click → Quick Actions → Remove Background).
2. Name it `ladybug.png` or `catnoir.png`.
3. Convert it at [lvgl.io/tools/imageconverter](https://lvgl.io/tools/imageconverter) (use the **LVGL v8** version): Color format **CF_TRUE_COLOR_ALPHA**, Output **C array**.
4. Replace the matching `.c` file in the **MiraculousCharm** folder with yours.
5. Open your new `.c` file and replace the first ~13 lines (from `#ifdef __has_include` to the second `#endif`) with `#include <lvgl.h>`.

</details>

---

**Credits:** screen and touch driver code from Waveshare's ESP32-S3-Touch-LCD-1.46 example · graphics by [LVGL](https://lvgl.io) (MIT license, included in `libraries/lvgl`)

*Fan project made for fun. Not affiliated with or endorsed by the creators of Miraculous.*
