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
int tileSeed = 123456789;
// tileset
vec4 grass1 = { 0, 0, 16, 16 };
vec4 grass2 = { 16, 0, 16, 16 };
vec4 grass3 = { 32, 0, 16, 16 };
vec4 grass4 = { 48, 0, 16, 16 };
vec4 grassBlank = { 0, 96, 16, 16 }; // solid green
// detailed tiles
vec4 pebbles = { 0, 16, 16, 16 };
vec4 flowers = { 32, 16, 16, 16 };
vec4 mushrooms = { 48, 16, 16, 16 };
vec4 shrub = { 64, 16, 16, 16 };
vec4 twig = { 80, 16, 16, 16 };
vec4 bone = { 96, 16, 16, 16 };

vec4 tileRand(ivec2 coord) {
  // these values stolen from Optimized Spatial Hashing for Collision Detection of Deformable Objects
  // by Matthias Teschner, Bruno Heidelberger, Matthias Muller, Danat Pomeranets, and Markus Gross.
  // this isn't spatial hashing for deformable objects I just like the numbers ok! Ty guys!
  uint hash = (uint(coord.x) * 73856093u) ^ (uint(coord.y) * 19349663u) ^ (uint(tileSeed) * 83492791u);

  uint rand = hash % 100u;

  if (rand < 99u) {
    // choose a basic tile and shit the hash a little bit too.
    uint rand2 = (hash >> 8u) % 6u;
    switch (rand2) {
    case 0:
      return grass1;
    case 1:
      return grass2;
    case 2:
      return grass3;
    case 3:
      return grass4;
    default:
      return grassBlank;
    }
  } else {
      uint rand3 = (hash >> 7u) % 7u;
      switch (rand3) {
      case 0:
        return pebbles;
      case 1:
        return flowers;
      case 2:
        return mushrooms;
      case 3:
        return shrub;
      case 4:
        return twig;
      case 5:
        return bone;
      default:
        return grassBlank;
      }
    }
}

// pixel offset within the tile.
ivec2 tilePos(float worldX, float worldY, vec2 tileCoord) {
  float x = worldX - tileCoord.x * tileSize;
  float y = worldY - tileCoord.y * tileSize;

  return ivec2(int(x), int(y));  
}

// tile coord (which square of the world this is)
ivec2 tileAt(float x, float y) {
  float tileX = floor(x / tileSize);
  float tileY = floor(y / tileSize);
  
  return ivec2(int(tileX), int(tileY));
}

void main() {

  // screen-to-world
  float worldX = ((gl_FragCoord.x - cameraOffset.x) / cameraZoom) + cameraTarget.x;
  // openGL Y is zero from the bottom not the top so we have to flip Y
  float worldY = ((float(screenHeight) - gl_FragCoord.y) - cameraOffset.y) / cameraZoom + cameraTarget.y;

  // get the tile coordinate (ie, 16 px tile addressed like 0,0, 0,1, 0,2...)
  ivec2 thisTileIndex = tileAt(worldX, worldY);
  // randomize which tile from the tileset to use
  vec4 thisTileRand = tileRand(thisTileIndex);
  // get its corner
  ivec2 thisTileCorner = ivec2(int(thisTileRand.x), int(thisTileRand.y));
  // get the offset within the tile
  ivec2 thisTilePos = tilePos(worldX, worldY, thisTileIndex);
  // determine the texel from corner + offset
  ivec2 thisTexel = ivec2(thisTileCorner.x + thisTilePos.x, thisTileCorner.y + thisTilePos.y);

  finalColor = texelFetch(texture0, thisTexel, 0);
}
