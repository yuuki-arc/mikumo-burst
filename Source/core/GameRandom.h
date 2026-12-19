#ifndef __mikumoburst__GameRandom__
#define __mikumoburst__GameRandom__

#include <cstdint>
#include <random>

/**
 *  arc4random() の代替（arc4random は Web/WASM 環境で使えないため）
 */
class GameRandom
{
public:
    static uint32_t next()
    {
        static std::mt19937 engine{std::random_device{}()};
        return static_cast<uint32_t>(engine());
    }
};

#endif /* defined(__mikumoburst__GameRandom__) */
