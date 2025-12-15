#include <iostream>
#include <string>
#include <cstdlib> // Rastgele sayi icin
#include <ctime>   // Zaman fonksiyonu icin

using namespace std;

class Gladiator {
public:
    string name;
    int health;
    int maxHealth;
    int attackPower;
    int healPotions;

    Gladiator(string n, int h, int atk) {
        name = n;
        maxHealth = h;
        health = h;
        attackPower = atk;
        healPotions = 3; 
    }

    void takeDamage(int dmg) {
        health -= dmg;
        if (health < 0) health = 0;
        cout << ">> " << name << " " << dmg << " hasar aldi! (Kalan Can: " << health << ")" << endl;
    }

    int attack() {
        int damage = attackPower + (rand() % 10); 
        return damage;
    }

    void heal() {
        if (healPotions > 0) {
            int healAmount = 30;
            health += healAmount;
            if (health > maxHealth) health = maxHealth;
            healPotions--;
            cout << "++ " << name << " iksir icti ve " << healAmount << " can kazandi! (Kalan Iksir: " << healPotions << ")" << endl;
        } else {
            cout << "!! Hic iksirin kalmadi!" << endl;
        }
    }

    bool isAlive() {
        return health > 0;
    }
};

void gameLoop() {
    srand(time(0)); 

    cout << "=== GLADYATOR ARENASINA HOS GELDINIZ ===" << endl;
    string playerName;
    cout << "Kahraman, ismin nedir? ";
    cin >> playerName;

    Gladiator player(playerName, 100, 15);
    Gladiator enemy("Vahsi Ork", 80, 12);

    cout << "\nKarsina " << enemy.name << " cikti! Savas basliyor!\n" << endl;

    while (player.isAlive() && enemy.isAlive()) {
        cout << "----------------------------------------" << endl;
        cout << player.name << " (HP: " << player.health << ") vs " << enemy.name << " (HP: " << enemy.health << ")" << endl;
        cout << "1. Saldir\n2. Iksir Ic (" << player.healPotions << " Kaldi)\nSecimin: ";
        
        int choice;
        cin >> choice;

        if (choice == 1) {
            int dmg = player.attack();
            cout << "\n[SEN] Kilicini savurdun!" << endl;
            enemy.takeDamage(dmg);
        } else if (choice == 2) {
            player.heal();
        } else {
            cout << "\n[HATA] Gecersiz hamle, sirani kaybettin!" << endl;
        }

        if (enemy.isAlive()) {
            int enemyDmg = enemy.attack();
            cout << "\n[DUSMAN] " << enemy.name << " sana saldirdi!" << endl;
            player.takeDamage(enemyDmg);
        }
    }

    cout << "\n========================================" << endl;
    if (player.isAlive()) {
        cout << "TEBRIKLER " << player.name << "! Dusmani yendin ve arenanin sampiyonu oldun! 🏆" << endl;
    } else {
        cout << "MAALESEF... " << enemy.name << " seni yendi. GAME OVER. 💀" << endl;
    }
}

int main() {
    gameLoop();
    system("pause");
    return 0;
}