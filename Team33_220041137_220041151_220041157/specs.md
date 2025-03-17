### Texture Asset Specification:

#### Texture N P

```text
  Texture Name      N       std::string (it will have no spaces)
  Texture FilePath  P       std::string (it will have no spaces)
```

### Animation Asset Specification:

#### Animation N T F S

```text
  Animation Name    N       std::string (it will have no spaces)
  Texture Name      T       std::string (refers to an existing texture)
  Frame Count       F       int (number of frames in the Animation)
  Anim Speed        S       int (number of game frames between anim frames)
```

### Font Asset Specification:

#### Font N P

```text
  Font              N       std::string (it will have no spaces)
  Font File Path    P       std::string (it will have no spaces)
```

--------------------------------------

### Level specification File




### Tile Entity Specification:

#### Tile N GX GY

```text
  Animation Name    N       std::string (Animation asset name for this tile)
  GX Grid X Pos     GX      float
  GY Grid Y Pos     GY      float
```

### Decoration Entity Specification:

#### Dec N X Y

```text
  Animation Name    N       std::string (Animation asset name for this tile)
  X Position        X       float
  Y Position        Y       float
```

### Player Specification:

#### Player X Y CW CH SX SY SM GY B

```text
  GX, GY Grid Pos   X, Y    float, float (starting position of player)
  BoundingBox W/H   CW, CH  float, float
  Left/Right Speed  SX      float
  Jump Speed        SY      float
  Max Speed         SM      float
  Gravity           GY      float
  Bullet Animation  B       std::string (Animation asset name for this tile)
```
