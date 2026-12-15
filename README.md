# OG Miraculous ✨ Tap-to-Switch Charm

A round screen charm that shows your favourite design and **switches to the next one every time you tap it**.

Built on the **Waveshare ESP32-S3-Touch-LCD-1.46** (1.46" round 412×412 touchscreen).

<p align="center">
  <img src="images/IMG_8475.jpg" width="300" alt="The charm showing the ladybug design">
  &nbsp;&nbsp;
  <img src="images/IMG_8474.jpg" width="300" alt="The charm after a tap, showing the cat paw design">
</p>
<p align="center"><i>Tap the screen to switch designs 🐞 → 🐾</i></p>

> This repo has all the **code**. The pictures are up to you: you convert your own images and drop them in (Step 6). That way it works with any designs you want.

---

## 🛒 What you need

| Item | Notes |
|---|---|
| **Waveshare ESP32-S3-Touch-LCD-1.46** | The round display board (the version with the cover glass) |
| **USB-C cable** | Must be a **data** cable. Some cheap cables only charge |
| **A computer** | Mac or Windows |
| **Optional, for wireless:** 3.7V LiPo battery with an **MX1.25 2-pin** plug | ~300–400 mAh. Check the **red wire goes to +** on the board before plugging in |

---

## 1️⃣ Install Arduino IDE

Download **Arduino IDE 2** from [arduino.cc/en/software](https://www.arduino.cc/en/software), install it and open it.

---

## 2️⃣ Add ESP32 support (version 3.1.1)

1. Go to **Tools → Board → Boards Manager…**
2. Search **esp32**
3. Find **esp32 by Espressif Systems**, pick **3.1.1** in the dropdown, and click **Install**

![Boards Manager](images/boards-manager.png)

> ⚠️ It has to be **3.1.1**. Newer versions break Waveshare's screen code.
> If Arduino ever pops up **"Updates available"**, click **Later**.

---

## 3️⃣ Get the LVGL library from Waveshare

1. Download Waveshare's example package for the **ESP32-S3-Touch-LCD-1.46** from their docs page: [docs.waveshare.com/ESP32-S3-Touch-LCD-1.46](https://docs.waveshare.com/ESP32-S3-Touch-LCD-1.46/Resources-And-Documents)
2. Unzip it and open `example → Arduino-3.1.1 → libraries`
3. Copy the **`lvgl`** folder into your Arduino **libraries** folder:
   - **Mac:** `Documents/Arduino/libraries`
   - **Windows:** `Documents\Arduino\libraries`
   - (Create the `libraries` folder if it doesn't exist)

> ⚠️ Use Waveshare's copy (LVGL 8.3). Don't update it from Library Manager. LVGL 9 won't work.

---

## 4️⃣ Put this project in your Arduino folder

Download this repo (green **Code** button → **Download ZIP**), unzip it, and move the **`MiraculousCharm`** folder into `Documents/Arduino`.

![Folder layout](images/folder-layout.png)

> Arduino looks for libraries next to your **Sketchbook location**. You can check it in **Arduino IDE → Settings** (Mac) or **File → Preferences** (Windows). It should be the `Arduino` folder that contains `libraries`.

---

## 5️⃣ Plug in the board and pick these settings

Plug the board in with USB-C, open **`MiraculousCharm/MiraculousCharm.ino`**, then set everything in the **Tools** menu:

![Tools menu settings](images/tools-settings.png)

| Setting | Choose |
|---|---|
| **Board** | ESP32S3 Dev Module |
| **Port** | the one that appeared when you plugged in (Mac: `/dev/cu.usbmodem…`, Windows: `COM…`) |
| **USB CDC On Boot** | Enabled |
| **Flash Size** | 16MB (128Mb) ← set this **before** the partition |
| **Partition Scheme** | 16M Flash (3MB APP/9.9MB FATFS) |
| **PSRAM** | OPI PSRAM |

> 💡 These settings can reset after changing the ESP32 version, so double-check them if something fails.

---

## 6️⃣ Add your pictures

The code shows **2 pictures**, called `ladybug` and `catnoir`. If you only add one, it just shows that one.

For each picture:

1. **Make it round and centred** with the design filling the circle.
2. **Remove the background** (optional, but it looks better). On a Mac: right-click the image in Finder → **Quick Actions → Remove Background**.
3. **Resize it** to **220–280 px wide**. On a Mac: open it in Preview → **Tools → Adjust Size** → set the units to **pixels**.
   *(The board has limited space, so keep them small. The code stretches them to fill the screen.)*
4. **Rename the file** to exactly `ladybug.png` or `catnoir.png` (lowercase).
5. **Convert it** with the LVGL image converter: [lvgl.io/tools/imageconverter](https://lvgl.io/tools/imageconverter). Use the **LVGL v8** version linked on that page.
   - **Name:** `ladybug` (or `catnoir`)
   - **Color format:** `CF_TRUE_COLOR_ALPHA` (or `CF_TRUE_COLOR` if you kept the background)
   - **Output format:** `C array`
6. Put the `.c` file in the **`MiraculousCharm`** folder.
7. Open the `.c` file and replace the first ~13 lines (the block from `#ifdef __has_include` down to the second `#endif`) with:
   ```c
   #include <lvgl.h>
   ```

> 💡 If a picture looks smaller than the others, change its number in `BadgeGallery_UI.ino` (for example `1.08f` → `1.12f`).

---

## 7️⃣ Upload!

Click the **→ Upload** arrow at the top left.

![Upload button](images/upload-button.png)

The **first upload takes a few minutes** because it builds everything. After that it's quick. When it says **"Hard resetting…"**, it's done.

**Tap the screen to switch designs!** 🐞

---

## 🔧 Troubleshooting

| Error | Fix |
|---|---|
| `lvgl.h: No such file or directory` | The library isn't where Arduino looks. Redo Step 3 and check your **Sketchbook location** (Step 4) |
| Lots of errors in `esp_lcd_spd2010.c` or `Display_SPD2010.cpp` | Wrong ESP32 version. Go back to **3.1.1** (Step 2) |
| `Sketch too big` / `text section exceeds available space` | Set **Flash Size 16MB** and the **16M Flash (3MB APP…)** partition (Step 5). Still too big? Make your pictures smaller (220 px or less) |
| `expected identifier... before '-' token` in a `.c` file | The picture's name has spaces or dashes. Rename the PNG (Step 6.4) and convert it again |
| Upload stuck on `Connecting……` | Hold the **BOOT** button, tap **RESET** (or unplug and replug), then let go |
| No port shows up | Try a different USB-C cable. It might be charge-only |
| Screen says *"Add your pictures!"* | It works! Now add your `.c` files (Step 6) |

---

## 🔋 Making it wireless

Plug a **3.7V LiPo with an MX1.25 plug** into the battery socket on the back of the board (**red wire → +**). Press the **PWR** button to turn it on, and hold it to turn it off. Plugging in USB-C charges the battery.

---

## Credits

- Display, touch and board driver code: **Waveshare** ESP32-S3-Touch-LCD-1.46 example (Arduino-3.1.1)
- Graphics: **LVGL 8.3**
- Tap-to-switch charm code: this project

*Fan project made for fun. Not affiliated with or endorsed by the creators of Miraculous.*
