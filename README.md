# Picture button

A tile that shows one big picture and runs something in Home Assistant when it is tapped: a script, a scene or a
button. It is made for children who cannot read yet: the picture is the label, and there is no text on the tile.

The picture is the one Home Assistant has for the tile's entity (its `entity_picture`). A tap calls `script.turn_on`, `scene.turn_on`, `button.press` or `input_button.press`,
whichever fits the entity.

## Set up

For each picture you make one **image entity** in Home Assistant and choose it as the tile's entity. A tap runs the
script (or scene, or button) you choose in the option **Runs**.

1. Put the picture in `/config/www/`, for example `/config/www/kids/bobo.jpg` (a JPG of 480 x 480 pixels is enough).
2. Make the image entity, in the browser: **Settings, Devices & services, Helpers, Create helper, Template, Image**.
   Give it a name (`Bobo picture`) and the address of the picture, for example
   `http://homeassistant.local:8123/local/kids/bobo.jpg` (the address of your Home Assistant, where it can reach itself).
3. Add the plugin to a screen in Tessera. The screen builds once.
4. In Layout, place the **Picture button** tile from the library's Plugins group, at any size (2x2 is good for a child).
   In the inspector choose the image entity as the tile's entity and, under **Runs**, the script.
5. Set the script to `mode: single`, so a second start while it runs does nothing.

Why an image entity: the Tessera app fetches a picture through Home Assistant's `/api/`, and an image entity's picture
lies there (`/api/image_proxy/`). A picture at `/local/` that a script carries as its own `entity_picture` is not
served that way where Home Assistant runs under the Supervisor, so the tile could not show it.

## Options

- **Runs**: the script, scene or button a tap runs. Empty when the tile's own entity is one.
- **Fit**: cover fills the tile; contain shows the whole picture.
- **Name over the picture**: off by default.
- **Pause after a tap**: seconds in which another tap does nothing (2 by default, 0 for none).

## Good to know

- A board without the memory for pictures (the CYD, the Waveshare 3.5-inch, the Hosyond 4-inch) shows the tile's name
  instead of the picture. The tap still works.
- The picture is only fetched from Home Assistant itself (`/api/image_proxy/`, `/api/image/serve/`); the screen never
  reaches the internet.
- Where the picture does not come (no `entity_picture`, a wrong address), the tile's name stands on its place.
- The tap also lights the tile under the finger, as every tile does. Set the tile's `tap` option to "none" to switch
  taps off.

## Privacy

The plugin uses no service on the internet. Pictures come from your own Home Assistant, through Tessera's app.
