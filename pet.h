#ifndef PET_H
#define PET_H

#endif // PET_H
#pragma once        // if any header/library is called more than once, it automatically reads them only once

const int ECSTATIC = 0;
const int WELL_FED = 1;
const int CONTENT = 2;
const int HUNGRY = 3;
const int STARVING = 4;
const int EXP_PER_LEVEL = 100;

struct Pet {
    int hp = 100;
    int exp = 0;
    int level = 1;

    int state()
    {
        if (hp <= 100 && hp >= 80 )
            return ECSTATIC;
        else if (hp < 80 && hp >= 60)
            return WELL_FED;
        else if (hp < 60 && hp >= 40 )
            return CONTENT;
        else if (hp < 40 && hp >= 20)
            return HUNGRY;
        else
            return STARVING;
    }

    void addExp(int amount)
    {
        exp += amount;
        while (exp >= EXP_PER_LEVEL)        //when exp reaches 100, level up
        {
            level++;
            exp -= EXP_PER_LEVEL;        //bar resets after level up
        }

    }

    void loseHP(int amount)
    {
        hp -= amount;
        if (hp <= 0)        //if hp becomes 0, level down
        {
            if (level > 1)
                level--;
            hp = 19;        //so level doesnt keep dropping
        }
    }

    void gainHP(int amount)
    {
        hp += amount;
        if (hp > 100)
            hp = 100;
    }
};
