// BadgeGallery_UI.ino
// Shows your pictures full-screen on the round display. Tap the screen to switch.
//
// Add your own pictures: convert them with the LVGL v8 image converter and put
// ladybug.c / catnoir.c in this folder (see the README).
// Any picture that's missing is simply skipped, so the sketch always builds.

#include <lvgl.h>

extern "C" const lv_img_dsc_t ladybug  __attribute__((weak));
extern "C" const lv_img_dsc_t catnoir  __attribute__((weak));

struct Badge {
  const lv_img_dsc_t *pic;
  float extraZoom;   // 1.0 = fill the screen; raise it a little if a picture looks small
};

static Badge badges[] = {
  { &ladybug,  1.00f },
  { &catnoir,  1.15f },
};
static const int BADGE_SLOTS = sizeof(badges) / sizeof(badges[0]);

static lv_obj_t *img;
static int current = -1;

static void showBadge(int i)
{
  const lv_img_dsc_t *pic = badges[i].pic;
  lv_img_set_src(img, pic);
  lv_img_set_zoom(img, (int)(256 * 412 / pic->header.w * badges[i].extraZoom));
  lv_obj_center(img);
}

static void nextBadge(lv_event_t *e)
{
  for (int step = 1; step <= BADGE_SLOTS; step++) {
    int i = (current + step) % BADGE_SLOTS;
    if (badges[i].pic != NULL) {   // skip pictures that aren't in the folder
      current = i;
      showBadge(i);
      return;
    }
  }
}

void BadgeGallery_Create()
{
  lv_obj_t *scr = lv_scr_act();
  lv_obj_clean(scr);
  lv_obj_set_style_bg_color(scr, lv_color_black(), 0);
  lv_obj_set_style_bg_opa(scr, LV_OPA_COVER, 0);
  lv_obj_clear_flag(scr, LV_OBJ_FLAG_SCROLLABLE);

  img = lv_img_create(scr);
  nextBadge(NULL);   // show the first picture that exists

  if (current < 0) {
    // no pictures added yet
    lv_obj_t *label = lv_label_create(scr);
    lv_label_set_text(label, "Add your pictures!\nSee the README");
    lv_obj_set_style_text_color(label, lv_color_white(), 0);
    lv_obj_set_style_text_align(label, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_center(label);
  }

  // tap anywhere to switch
  lv_obj_add_flag(scr, LV_OBJ_FLAG_CLICKABLE);
  lv_obj_add_event_cb(scr, nextBadge, LV_EVENT_CLICKED, NULL);
}
