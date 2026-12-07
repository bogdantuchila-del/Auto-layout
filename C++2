// ФАЙЛ 2: декор
#pragma once
#include "Layout.hpp"

namespace al {
    // ID декор-объектов. Замени на свои любимые.
    inline const std::vector<int> DECO_IDS = {40, 1};

    inline int decoId(Gen& g) {
        return DECO_IDS[g.rnd(0, (int)DECO_IDS.size() - 1)];
    }

    // Маленькая симметричная группа
    inline void cluster(Gen& g, float x, float y) {
        int id = decoId(g);
        g.put(id, x, y);
        g.put(id, x + G, y);
        g.put(id, x - G, y);
        if (g.rnd(0, 1)) g.put(id, x, y + G);
    }

    // Декор на участке от from до to
    inline void decorate(Gen& g, float from, float to) {
        // у земли
        for (float x = from; x < to; x += G * g.rnd(3, 5)) {
            g.put(decoId(g), x, GROUND_Y + g.rnd(0, 1) * G);
        }
        // группы повыше
        int groups = g.rnd(1, 3);
        for (int i = 0; i < groups; i++) {
            float x = from + g.rnd(0, std::max(1, (int)((to - from) / G))) * G;
            float y = GROUND_Y + g.rnd(5, 8) * G;
            cluster(g, x, y);
        }
    }
}
