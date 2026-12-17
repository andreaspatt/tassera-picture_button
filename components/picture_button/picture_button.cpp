#include "picture_button.h"
#include "esphome/core/hal.h"
#include <string>

namespace esphome::picture_button {

using tessera::Font;
namespace ui = tessera::ui;

// The tile: one place for a picture over the whole card, and a tap that runs the tile's entity.
// The picture is the tile entity's own (`entity_picture`: for an image entity an address of /api/image_proxy/, which the
// Tessera app can always fetch; the address `entity:<entity>`, plugin API 0.17). A tap calls the action that fits the entity's domain: a script is run, a scene is
// turned on, a button is pressed. The name stands over the picture only when the caption option is on, or where the
// picture did not come, so a child sees nothing but the picture.
class ButtonTile : public tessera::Tile {
 public:
  explicit ButtonTile(const tessera::Plugin *plugin) : plugin_(plugin) {}

  void create(const tessera::TileContext &c) override {
    contain_ = std::string(c.options["fit"] | "cover") == "contain";
    caption_ = c.options["caption"] | false;
    pause_ms_ = static_cast<uint32_t>(c.options["pause"] | 2) * 1000U;
    name_ = c.name;
    entity_ = c.entity;
    target_ = roomy::text(std::string(c.options["target"] | ""));
    height_ = c.height;
    if (ui::pictures()) {
      place_ = ui::picture(c.parent);
      lv_obj_set_size(place_, c.width, c.height);
      lv_obj_set_pos(place_, 0, 0);
    }
    // The words: the name in the corner (caption), or the word that says why there is no picture.
    label_ = ui::label(c.parent, Font::BODY, place_ ? theme::INK : theme::MUTED);
    lv_obj_set_width(label_, c.width);
    lv_obj_set_style_text_align(label_, LV_TEXT_ALIGN_CENTER, 0);
    show_words();
  }

  void on_state(JsonObjectConst data) override {
    if (!place_) return;
    ui::set_picture(place_, address(), contain_ ? tessera::Fit::CONTAIN : tessera::Fit::COVER);
  }

  // Where the picture did not come, the words say so in the middle of the card; once it is here, they go again.
  void on_picture(lv_obj_t *place, tessera::PictureState state) override {
    if (place != place_) return;
    missing_ = state != tessera::PictureState::SHOWN;
    show_words();
    on_theme();
  }

  void on_theme() override { ui::set_color(label_, place_ && !missing_ ? theme::INK : theme::MUTED); }

  // A short tap: run the entity. A pause after each tap keeps small hands from starting it again and again.
  void on_tap() override {
    const std::string run = run_entity();
    if (run.empty()) return;
    const uint32_t now = millis();
    if (last_tap_ != 0 && now - last_tap_ < pause_ms_) return;
    const char *service = service_name(run);
    if (!service) return;
    if (tessera::action(service, run)) last_tap_ = now ? now : 1;
  }

 private:
  // The picture of the entity itself, by name instead of an address.
  std::string address() const {
    const std::string entity = roomy::plain(entity_);
    return entity.empty() ? std::string() : "entity:" + entity;
  }

  // What a tap runs: the entity of the option `target`, or the tile's own entity when that is a script, scene or button
  // (and not the picture's image entity).
  std::string run_entity() const {
    if (!target_.empty()) return roomy::plain(target_);
    const std::string entity = roomy::plain(entity_);
    return entity.rfind("image.", 0) == 0 ? std::string() : entity;
  }

  // What a tap calls, by the domain of the entity it runs.
  static const char *service_name(const std::string &entity) {
    if (entity.rfind("script.", 0) == 0) return "script.turn_on";
    if (entity.rfind("scene.", 0) == 0) return "scene.turn_on";
    if (entity.rfind("input_button.", 0) == 0) return "input_button.press";
    if (entity.rfind("button.", 0) == 0) return "button.press";
    return nullptr;
  }

  // The label: nothing over a picture unless the caption is on; the word "no picture" or the name's place otherwise.
  void show_words() {
    const bool say_none = !place_ || missing_;
    std::string words;
    if (entity_.empty() || run_entity().empty()) words = plugin_->text("choose");
    else if (say_none) words = name_.empty() ? plugin_->text("no_picture") : roomy::plain(name_);
    else if (caption_) words = roomy::plain(name_);
    ui::set_text(label_, words);
    if (say_none) {
      lv_obj_set_y(label_, (height_ - ui::line_height(Font::BODY)) / 2);
    } else {
      lv_obj_set_y(label_, height_ - ui::line_height(Font::BODY));
    }
    if (words.empty()) lv_obj_add_flag(label_, LV_OBJ_FLAG_HIDDEN);
    else lv_obj_remove_flag(label_, LV_OBJ_FLAG_HIDDEN);
  }

  const tessera::Plugin *plugin_;
  tessera::Text name_, entity_, target_;   // kept as long as the card: PSRAM first (docs/FIRMWARE_API.md, "Memory")
  bool contain_ = false, caption_ = false, missing_ = false;
  uint32_t pause_ms_ = 2000, last_tap_ = 0;
  int height_ = 0;
  lv_obj_t *place_{}, *label_{};
};

void PictureButton::setup() {
  // The id is the tile's id in the manifest; the core makes a ButtonTile for every card that shows one.
  add_tile("button", [this]() { return new ButtonTile(this); });
}

}  // namespace esphome::picture_button
