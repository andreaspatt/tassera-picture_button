# Picture button

A tile that shows one big picture and runs something in Home Assistant when it is tapped: a script, a scene or a
button. It is made for children who cannot read yet: the picture is the label, and there is no text on the tile.

The picture is the one Home Assistant has for the entity (its `entity_picture`), so the picture and the script live
together in Home Assistant. A tap calls `script.turn_on`, `scene.turn_on`, `button.press` or `input_button.press`,
whichever fits the entity.

## Set up

1. Put a picture in `/config/www/`, for example `/config/www/kids/bobo.png` (it is then `/local/kids/bobo.png`).
2. Give the script that picture, in `configuration.yaml` (Home Assistant needs a restart or "Reload core configuration"):

   ```yaml
   homeassistant:
     customize:
       script.bobo_siebenschlaefer:
         entity_picture: /local/kids/bobo.png
   ```

3. Add the plugin to a screen in Tessera. The screen builds once.
4. In Layout, place the **Picture button** tile from the library's Plugins group, at any size (2x2 is good for a
   child), and choose the script, scene or button in the inspector.
5. Set the script to `mode: single`, so a second start while it runs does nothing.

## Options

- **Fit**: cover fills the tile; contain shows the whole picture.
- **Name over the picture**: off by default.
- **Pause after a tap**: seconds in which another tap does nothing (2 by default, 0 for none).

## Good to know

- A board without the memory for pictures (the CYD, the Waveshare 3.5-inch, the Hosyond 4-inch) shows the tile's name
  instead of the picture. The tap still works.
- The picture is only fetched from Home Assistant itself (`/local/`, `/api/image/serve/`, `/api/image_proxy/`); the
  screen never reaches the internet.
- Where the picture does not come (no `entity_picture`, a wrong path), the tile's name stands on its place.
- The tap also lights the tile under the finger, as every tile does. Set the tile's `tap` option to "none" to switch
  taps off.

## Privacy

The plugin uses no service on the internet. Pictures come from your own Home Assistant, through Tessera's app.
