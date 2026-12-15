#version 330

// gl_fragCoord is the true gpu pixel position. fragTexCoord is from raylib. so we want to gl_fragCoord here

// in vec2 fragTexCoord;
in vec4 fragColor;

uniform float cameraZoom;
uniform vec2 cameraTarget;
uniform vec2 cameraOffset;
uniform int screenHeight;

uniform sampler2D texture0;

out vec4 finalColor;

// checkerboard colors
vec4 evenColor = vec4(0.65, 0.65, 0.65, 1.0);
vec4 oddColor = vec4(0.75, 0.75, 0.75, 1.0);

// tiles
int tileSize = 16;

// return an integer index of which tile this coordinate is at (tile 1, 2, 3, 4 etc...)
// later we'll map that integer value to a table of tileset indices
int tileAt(float x, float y) {
  float tileX = floor(x / tileSize);
  float tileY = floor(y / tileSize);
  
  return int(mod((tileX + tileY), 2.0));
}

void main() {

  // screen-to-world
  float worldX = ((gl_FragCoord.x - cameraOffset.x) / cameraZoom) + cameraTarget.x;
  float worldY = ((float(screenHeight) - gl_FragCoord.y) - cameraOffset.y) / cameraZoom + cameraTarget.y; // openGL Y is zero from the bottom not the top so we have to flip Y
  
  if (tileAt(worldX, worldY) == 0) {
    finalColor = evenColor; }
  else {
    finalColor = oddColor; }
}
