#ifndef CAPSULE_H
#define CAPSULE_H

#include <string>
using namespace std;

// One card record stored across all 3 data structures
struct Capsule {
    int capsule_id;
    string catchphrase;
    string pokemon_card;
    string badge_tier;
    int mood_score;
    string horizon_tag;
    long unlock_timestamp;
};

#endif