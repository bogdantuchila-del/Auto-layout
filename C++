// ФАЙЛ 1: лайоут (шипы, блоки, платформы) + общие вещи генератора
#pragma once
#include <Geode/Geode.hpp>
#include <random>
#include <algorithm>

using namespace geode::prelude;

namespace al {
    constexpr float G = 30.f;         // одна клетка
    constexpr float GROUND_Y = 15.f;  // центр блока на земле

    // ID объектов. Подправь под свои.
    constexpr int BLOCK = 1;
    constexpr int SPIKE = 8;
    constexpr int PAD   = 35;   // жёлтый пад
    constexpr int ORB   = 36;   // жёлтый орб

    struct Gen {
        LevelEditorLayer* lel;
        CCArray* created;       // сюда складываем всё созданное
        std::mt19937 rng;
        int difficulty;

        int rnd(int a, int b) { return std::uniform_int_distribution<int>(a, b)(rng); }

        // Пауза между препятствиями: чем выше сложность, тем короче
        int gap() { return rnd(9 - difficulty * 2, 11 - difficulty * 2); }

        GameObject* put(int id, float x, float y) {
            auto obj = lel->createObject(id, ccp(x, y), false);
            if (obj) created->addObject(obj);
            return obj;
        }
    };

    // Каждый паттерн возвращает свою ширину в клетках

    inline int spikes(Gen& g, float x) {
        int n = g.rnd(1, std::min(3, g.difficulty + 1));
        for (int i = 0; i < n; i++) g.put(SPIKE, x + i * G, GROUND_Y);
        return n;
    }

    inline int stairs(Gen& g, float x) {
        int h = g.rnd(2, 3 + g.difficulty / 2);
        for (int c = 0; c < h; c++)
            for (int r = 0; r <= c; r++) g.put(BLOCK, x + c * G, GROUND_Y + r * G);
        return h;
    }

    inline int platform(Gen& g, float x) {
        int len = g.rnd(4, 7);
        for (int i = 0; i < len; i++) {
            g.put(BLOCK, x + i * G, GROUND_Y + 4 * G);
            if (i % 2 == 0) g.put(SPIKE, x + i * G, GROUND_Y);
        }
        return len;
    }

    inline int padJump(Gen& g, float x) {      // пад -> летим на блоки
        g.put(PAD, x, GROUND_Y - 10.f);
        int len = g.rnd(2, 4);
        for (int i = 0; i < len; i++) g.put(BLOCK, x + (4 + i) * G, GROUND_Y + 3 * G);
        return 4 + len;
    }

    inline int orbField(Gen& g, float x) {     // поле шипов, над ним орб
        int n = g.rnd(4, 5);
        for (int i = 0; i < n; i++) g.put(SPIKE, x + i * G, GROUND_Y);
        g.put(ORB, x + (n / 2) * G, GROUND_Y + 2 * G);
        return n;
    }

    inline int blockSpike(Gen& g, float x) {   // блок, за ним шипы
        g.put(BLOCK, x, GROUND_Y);
        g.put(SPIKE, x + 2 * G, GROUND_Y);
        if (g.difficulty > 1) g.put(SPIKE, x + 3 * G, GROUND_Y);
        return 4;
    }

    // Выбирает случайный паттерн, возвращает ширину
    inline int randomPattern(Gen& g, float x) {
        int max = g.difficulty >= 3 ? 5 : (g.difficulty == 2 ? 4 : 3);
        switch (g.rnd(0, max)) {
            case 0: return spikes(g, x);
            case 1: return stairs(g, x);
            case 2: return blockSpike(g, x);
            case 3: return platform(g, x);
            case 4: return padJump(g, x);
            default: return orbField(g, x);
        }
    }
}
