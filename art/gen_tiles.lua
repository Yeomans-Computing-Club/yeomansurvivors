-- Generates a 16x16 grass/dirt/stone tileset into the active 128x128 sprite.
-- Usage: aseprite -b tiles.aseprite --script gen_tiles.lua   (overwrites tiles.aseprite)
local spr = app.activeSprite
local img = Image(spr.width, spr.height, ColorMode.RGB)
local pc = app.pixelColor

local function hex(h)
  return pc.rgba(tonumber(h:sub(1,2),16), tonumber(h:sub(3,4),16), tonumber(h:sub(5,6),16), 255)
end

local C = {
  G0=hex"2f4a24", G1=hex"3e6b2f", G2=hex"4f8a3a", G3=hex"6aa646", G4=hex"8cc25a",
  D0=hex"4a3020", D1=hex"6b4a2e", D2=hex"8a6440", D3=hex"a88058",
  S0=hex"3a3a44", S1=hex"5c5c68", S2=hex"82828e", S3=hex"a8a8b2",
  W=hex"ece6d6", W2=hex"c8c0a8", Y=hex"f0d050", O=hex"e08a30",
  R=hex"c8403c", R2=hex"8e2a2a", P=hex"b070d0", K=hex"1e1e24",
}

local seed = 1
local function setSeed(s) seed = s end
local function rnd()
  seed = (seed * 1103515245 + 12345) % 2147483648
  return seed / 2147483648
end

local ox, oy = 0, 0
local function at(tx, ty) ox, oy = tx*16, ty*16 end
local function px(x, y, c)
  if c and x >= 0 and x < 16 and y >= 0 and y < 16 then img:drawPixel(ox+x, oy+y, c) end
end

local function stamp(x, y, rows, map)
  for j, row in ipairs(rows) do
    for i = 1, #row do
      local c = map[row:sub(i,i)]
      if c then px(x+i-1, y+j-1, c) end
    end
  end
end

---------------------------------------------------------------- textures
-- Low-frequency texture: flat base color plus a few short dashes (no single-pixel speckle).
-- marks = { {color, count, minLen, maxLen}, ... }; dashes stay 1px inside the tile edge.
local function makeTex(s, base, marks)
  setSeed(s)
  local t = {}
  for y = 0, 15 do t[y] = {} for x = 0, 15 do t[y][x] = base end end
  for _, m in ipairs(marks) do
    for _ = 1, m[2] do
      local len = m[3] + math.floor(rnd() * (m[4] - m[3] + 1))
      local x0 = 1 + math.floor(rnd() * (14 - len))
      local y0 = 1 + math.floor(rnd() * 14)
      for x = x0, x0 + len - 1 do t[y0][x] = m[1] end
    end
  end
  return t
end

local function grassTex(s)
  return makeTex(s, C.G2, { {C.G1, 4, 2, 3}, {C.G3, 2, 2, 2} })
end

local function dirtTex(s)
  return makeTex(s, C.D2, { {C.D1, 4, 2, 3}, {C.D3, 2, 2, 2} })
end

-- Cobbles: two rows of stones per tile, offset splits; wraps every 16px.
local SPLITS = { {[0]=true, [6]=true, [11]=true}, {[3]=true, [9]=true, [14]=true} }
local function cobbleColor(x, y)
  x, y = x % 16, y % 16
  local row = (y < 8) and 1 or 2
  local ly = y % 8
  local s = SPLITS[row]
  if ly == 7 or s[x] then return C.S0, true end
  if ly == 0 or s[(x-1) % 16] then return C.S3 end
  if ly == 6 or s[(x+1) % 16] then return C.S1 end
  return C.S2
end

local function paint(t)
  for y = 0, 15 do for x = 0, 15 do px(x, y, t[y][x]) end end
end

local function fillGrass(s) paint(grassTex(s)) end
local function fillDirt(s) paint(dirtTex(s)) end

local function fillCobble(s)
  setSeed(s)
  for y = 0, 15 do for x = 0, 15 do px(x, y, (cobbleColor(x, y))) end end
end

---------------------------------------------------------------- sprites
local GM = { ["1"]=C.G1, ["3"]=C.G3, ["4"]=C.G4, g=C.G1 }
local TUFT_A = { "3.3", ".3." }
local TUFT_B = { "4..", "3.4", ".33" }

local function flower(x, y, petal, center)
  stamp(x, y, { ".p.", "pcp", ".p.", ".g." }, { p=petal, c=center, g=C.G1 })
end

local SM = { ["0"]=C.S0, ["1"]=C.S1, ["2"]=C.S2, ["3"]=C.S3, g=C.G0 }
local PEB   = { ".32.", "3221", ".11g" }
local PEB_S = { "32", "1g" }
local ROCK = {
  "....0000....",
  "..00333200..",
  ".0333322210.",
  ".0332222110.",
  "032222221110",
  "022222211110",
  ".0111111110.",
  "..00000000..",
  ".gggggggggg.",
}
local MUSH = {
  "..RRR..",
  ".RWRRR.",
  "RRRRRWR",
  "RWRRRRR",
  ".rrrrr.",
  "..EEw..",
  "..EEw..",
  ".gEEwg.",
}
local MUSH_S = { ".RR.", "RRWR", "rrrr", ".Ew.", "gEwg" }
local MM = { R=C.R, r=C.R2, W=C.W, E=C.W, w=C.W2, g=C.G1 }
local TALL = {
  "....4......",
  "..4.3...4..",
  "..3.3..43..",
  "4.3.33.3..4",
  "3..3.3.3.43",
  ".3.3.333.3.",
  ".33.33.33..",
  "..3333333..",
  "..1111111..",
}
local TWIG = {
  ".........2.",
  "........21.",
  "222....21..",
  "1112222222.",
  "...1111111.",
  "...gggggggg",
}
local TM = { ["2"]=C.D2, ["1"]=C.D0, g=C.G1 }
local BONE = {
  "EE......EE",
  "EEEEEEEEEw",
  "wEwwwwwwEw",
  "ww......ww",
  ".gggggggg.",
}
local SKULL = {
  "..EEE..",
  ".EEEEE.",
  "EEEEEEw",
  "EKKEKKw",
  "EKKEKKw",
  "wEEKEEw",
  ".wEEEw.",
  ".EwEwE.",
  ".ggggg.",
}
local BM = { E=C.W, w=C.W2, K=C.K, g=C.G1 }

---------------------------------------------------------------- blob masks
local WOB = { 4,4,4,5,5,4,4,3,3,3,4,4,5,4,4,4 }
local function w(t) return WOB[(t % 16) + 1] end
local function d2(x, y, cx, cy) local dx, dy = x+0.5-cx, y+0.5-cy return dx*dx + dy*dy end

-- true if (x,y) is part of the dirt/stone fill. Grass sides: t,b,l,r.
-- Inner corners (small grass blob in a corner): itl,itr,ibl,ibr.
local function inside(x, y, c)
  if c.t and y < w(x) then return false end
  if c.b and y > 15 - w(15-x) then return false end
  if c.l and x < w(15-y) then return false end
  if c.r and x > 15 - w(y) then return false end
  if c.t and c.l and x < 7 and y < 7 and d2(x,y,7,7) > 9 then return false end
  if c.t and c.r and x > 8 and y < 7 and d2(x,y,9,7) > 9 then return false end
  if c.b and c.l and x < 7 and y > 8 and d2(x,y,7,9) > 9 then return false end
  if c.b and c.r and x > 8 and y > 8 and d2(x,y,9,9) > 9 then return false end
  if c.itl and d2(x,y,0,0)   < 20.25 then return false end
  if c.itr and d2(x,y,16,0)  < 20.25 then return false end
  if c.ibl and d2(x,y,0,16)  < 20.25 then return false end
  if c.ibr and d2(x,y,16,16) < 20.25 then return false end
  return true
end

local function blob(tx, ty, cfg, kind, s)
  at(tx, ty)
  fillGrass(s)
  local dirt = dirtTex(s + 7)
  for y = 0, 15 do for x = 0, 15 do
    if inside(x, y, cfg) then
      local rim = not (inside(x-1,y,cfg) and inside(x+1,y,cfg) and inside(x,y-1,cfg) and inside(x,y+1,cfg))
      if kind == "dirt" then
        px(x, y, rim and C.D1 or dirt[y][x])
      else
        px(x, y, rim and C.S0 or (cobbleColor(x, y)))
      end
    end
  end end
end

---------------------------------------------------------------- row 0: grass
for i = 0, 7 do at(i, 0); fillGrass(10 + i) end
at(4,0); stamp(3,3,TUFT_A,GM); stamp(10,6,TUFT_B,GM); stamp(5,11,TUFT_A,GM)
at(5,0); stamp(2,9,TUFT_B,GM); stamp(11,11,TUFT_A,GM); flower(9,2,C.Y,C.O)
at(6,0); flower(2,3,C.W,C.Y); flower(10,7,C.W,C.Y); flower(4,11,C.W,C.Y)
at(7,0); stamp(3,4,TUFT_B,GM); stamp(9,10,TUFT_A,GM); flower(10,2,C.P,C.Y)

---------------------------------------------------------------- row 1: decorations
for i = 0, 7 do at(i, 1); fillGrass(100 + i) end
at(0,1); stamp(3,4,PEB,SM); stamp(10,3,PEB_S,SM); stamp(8,10,PEB,SM); stamp(4,11,PEB_S,SM)
at(1,1); stamp(2,4,ROCK,SM)
at(2,1)
flower(2,2,C.Y,C.O); flower(8,1,C.W,C.Y); flower(11,6,C.P,C.Y)
flower(4,7,C.W,C.Y); flower(9,10,C.Y,C.O); flower(2,11,C.P,C.Y)
stamp(6,4,TUFT_A,GM); stamp(12,11,TUFT_A,GM)
at(3,1); stamp(3,3,MUSH,MM); stamp(10,9,MUSH_S,MM)
at(4,1); stamp(2,4,TALL,GM)
at(5,1); stamp(2,5,TWIG,TM)
at(6,1); stamp(3,6,BONE,BM)
at(7,1); stamp(4,3,SKULL,BM)

---------------------------------------------------------------- rows 2-4: blob sets
local B3 = {
  { {t=true,l=true}, {t=true}, {t=true,r=true} },
  { {l=true},        {},       {r=true}        },
  { {b=true,l=true}, {b=true}, {b=true,r=true} },
}
for j = 1, 3 do for i = 1, 3 do
  blob(i-1, j+1, B3[j][i], "dirt",  200 + j*3 + i)  -- cols 0-2
  blob(i+2, j+1, B3[j][i], "stone", 300 + j*3 + i)  -- cols 3-5
end end

-- inner corners: 2x2 forms a grass island inside the fill
local IC = { { {ibr=true}, {ibl=true} }, { {itr=true}, {itl=true} } }
for j = 1, 2 do for i = 1, 2 do
  blob(5+i, j+1, IC[j][i], "dirt",  400 + j*2 + i)  -- cols 6-7, rows 2-3
  blob(5+i, j+3, IC[j][i], "stone", 500 + j*2 + i)  -- cols 6-7, rows 4-5
end end

---------------------------------------------------------------- row 5: fill variants
at(0,5); fillDirt(600)
stamp(3,3,{ ".32.", "3221", ".11." },SM); stamp(10,8,{ "32", "11" },SM); stamp(5,11,{ "32", "11" },SM)

at(1,5); fillDirt(601)
stamp(4,4,TUFT_B,GM); stamp(10,9,TUFT_A,GM); stamp(3,11,TUFT_A,GM)

at(2,5); setSeed(602)
for y = 0, 15 do for x = 0, 15 do
  local c, mortar = cobbleColor(x, y)
  -- moss creeps along the mortar in two patches
  if mortar and (d2(x,y,4,7) < 12 or d2(x,y,11,14) < 10) then c = C.G1 end
  px(x, y, c)
end end

at(3,5); fillCobble(603)
stamp(1,1,{ "0...", ".00.", "...0", "...0", "..0." },{ ["0"]=C.S0 })
stamp(9,9,{ "00..", "..00", "...0" },{ ["0"]=C.S0 })

---------------------------------------------------------------- commit
local cel = spr.layers[1]:cel(1)
cel.image = img
cel.position = Point(0, 0)
spr:saveAs(spr.filename)
print("saved", spr.filename)
