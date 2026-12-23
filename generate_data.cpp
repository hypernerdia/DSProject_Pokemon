#include <iostream>
#include <fstream>
#include <cstdlib>
#include <string>

using namespace std;

int main() {
    srand(42); // Fixed seed so every run creates the same dataset

    string quotes[] = {
        "On top of the MOOOON",
        "WHO MADE THISSSS",
        "Sorry I forgot",
        "This iconic, electronic",
        "Because I'm SUPER-STAR",
        "I am 5 apples tall",
        "New kidz on the block",
        "Mint Chocolate CHICKEN",
        "Feeling the pop right now",
        "Running to the future"
    };
    string cards[] = {
        "Pikachu-Illustrator", "Raichu-Holo", "Eevee-VMAX", "Charizard-Base",
        "Squirtle-Starter", "Bulbasaur-Promo", "Gengar-EX", "Sylveon-GX",
        "Togepi-Vintage", "Lucario-FullArt", "Mew-Secret", "Snorlax-Chunk"
    };
    string tiers[] = {
        "Common", "Uncommon", "Rare", "Holo-Rare",
        "Reverse-Holo", "Full-Art", "Secret-Rare", "Starter-Promo"
    };
    string tags[] = {
        "NOW_OR_NEVER", "FUTURE_RUN", "ETERNITY", "ICONIK",
        "HERE_I_AM", "SAY_MY_NAME", "BLUE_SHIFT", "GOOD_SO_BAD"
    };

    ofstream file("capsules_100k.csv");
    if (!file.is_open()) {
        cout << "Error creating capsules_100k.csv\n";
        return 1;
    }

    file << "capsule_id,catchphrase,pokemon_card,badge_tier,mood_score,horizon_tag,unlock_timestamp\n";

    const int TOTAL = 100000;
    int* ids = new int[TOTAL];
    for (int i = 0; i < TOTAL; i++) ids[i] = i + 1;

    // Shuffle IDs so tree inserts are not already sorted
    for (int i = TOTAL - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = ids[i];
        ids[i] = ids[j];
        ids[j] = temp;
    }

    for (int i = 0; i < TOTAL; i++) {
        int mood = (rand() % 100) + 1;
        long unlock = 1700000000 + (rand() % 500000);
        file << ids[i] << "," << quotes[rand() % 10] << "," << cards[rand() % 12] << ","
             << tiers[rand() % 8] << "," << mood << "," << tags[rand() % 8] << "," << unlock << "\n";
    }

    delete[] ids;
    file.close();
    cout << "Generated capsules_100k.csv (100,000 rows)\n";
    return 0;
}
