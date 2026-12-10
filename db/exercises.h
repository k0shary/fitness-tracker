#ifndef EXERCISES_H
#define EXERCISES_H

class Exercise {
public:
    int  id;
    char name[64];
    char muscle_group[32];
    char description[256];
};

#define EXERCISES_SCHEMA \
    "CREATE TABLE IF NOT EXISTS exercises (" \
    " id INTEGER PRIMARY KEY AUTOINCREMENT," \
    " name TEXT UNIQUE NOT NULL," \
    " muscle_group TEXT NOT NULL," \
    " description TEXT NOT NULL);" \
    "INSERT OR IGNORE INTO exercises (name, muscle_group, description) VALUES" \
    " ('Bench Press', 'Chest', 'Lie on a bench and press the bar upward.')," \
    " ('Squat', 'Legs', 'Lower your hips with the bar on your back, then stand.')," \
    " ('Deadlift', 'Back', 'Lift the bar from the floor to hip height.')," \
    " ('Overhead Press', 'Shoulders', 'Press the bar from shoulders to overhead.')," \
    " ('Pull-up', 'Back', 'Pull your chin above a fixed bar.')," \
    " ('Barbell Row', 'Back', 'Row the bar to your lower chest while hinged.')," \
    " ('Bicep Curl', 'Arms', 'Curl the weight up by bending the elbow.')," \
    " ('Plank', 'Core', 'Hold a straight line on forearms and toes.');"

int exercise_list(Exercise *out, int max);

#endif
