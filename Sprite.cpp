#include "Sprite.h"
#include "Chars.h"
#include "VVram.h"
#include "Vram.h"

constexpr byte InvalidCode = 0xff;
struct Sprite {
    byte x, y;
    byte code;
};
Sprite Sprites[SpriteCount];

void HideAllSprites()
{
    for (auto pSprite = Sprites; pSprite < Sprites + SpriteCount; ++pSprite) {
        pSprite->code = InvalidCode;
    }
}


void ShowSprite(ptr<Movable> pMovable, byte code)
{
    auto pSprite = Sprites + pMovable->sprite;
    pSprite->x = pMovable->x;
    pSprite->y = pMovable->y + StageTop;
    pSprite->code = code;
}


void HideSprite(byte index) 
{
    auto pSprite = Sprites + index;
    pSprite->code = InvalidCode;
}


void DrawSprites()
{
    for (auto pSprite = Sprites; pSprite < Sprites + SpriteCount; ++pSprite) {
        if (pSprite->code != InvalidCode) {
            ptr<byte> pFront;
            byte y, c;
            y = pSprite->y;
            pFront = VVramFront + VVramOffset(pSprite->x, y);
            c = pSprite->code;
            pFront[0] = c; 
            ++c; pFront[1] = c;
            ++c; pFront[VVramWidth] = c;
            ++c; pFront[VVramWidth + 1] = c;
        }
    }
}
