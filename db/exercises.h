#ifndef EXERCISES_H
#define EXERCISES_H

class Exercise {
public:
    int  id;
    char name[64];
    char muscle_group[32];
    char description[256];
};

int exercise_list(class Exercise *out, int max);

#endif
