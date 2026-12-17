# Changelog

## 0.2.0
- The picture now comes from an `image` entity (a Template helper "Image"), and a new option `target` names the script, scene or
  button a tap runs. A script's own `entity_picture` at `/local/...` is not served through the Supervisor's proxy, so the
  app could not fetch it. A script, scene or button as the tile's entity still works when it has such a picture.

## 0.1.0
- First version: a tile that shows the picture of a script, scene or button and runs it when tapped. A pause after each
  tap keeps repeated taps away. Needs a screen with plugin API 0.17.
