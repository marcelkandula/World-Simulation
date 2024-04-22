#include <iostream>
#include <vector>
#include <Windows.h>
#include <ctime>
#include <cstdlib>
#include <string>
#include <algorithm>    
#include <conio.h>

#include "Organism.h"
#include "World.h"
#include "Animal.h"
#include "Plant.h"


using namespace std;

void gotoxy(int x, int y)
{
    COORD c;
    c.X = x;
    c.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

void stworz_Wilki(World& world) {
    int x, y;
    int n = rand() % 3 + 2;

    for (int i = 0; i < n; i++) {
        x = rand() % (world.getWidth() - 2) + 1;
        y = rand() % (world.getHeight() - 2) + 1;
        Wilk* wilk = new Wilk(x, y, world);
        while (!world.addOrganism(wilk, x, y)) {
            delete wilk;
            x = rand() % (world.getWidth() - 2) + 1;
            y = rand() % (world.getHeight() - 2) + 1;
            wilk = new Wilk(x, y, world);
        }
    }
}

void stworz_Owce(World& world) {
    int x, y;
    int n = rand() % 3 + 2;

    for (int i = 0; i < n; i++) {
        x = rand() % (world.getWidth() - 2) + 1;
        y = rand() % (world.getHeight() - 2) + 1;
        Owca* owca = new Owca(x, y, world);
        while (!world.addOrganism(owca, x, y)) {
            delete owca;
            x = rand() % (world.getWidth() - 2) + 1;
            y = rand() % (world.getHeight() - 2) + 1;
            owca = new Owca(x, y, world);
        }
    }
}

void stworz_Lisy(World& world) {
    int x, y;
    int n = rand() % 3 + 2;

    for (int i = 0; i < n; i++) {
        x = rand() % (world.getWidth() - 2) + 1;
        y = rand() % (world.getHeight() - 2) + 1;
        Lis* lis = new Lis(x, y, world);
        while (!world.addOrganism(lis, x, y)) {
            delete lis;
            x = rand() % (world.getWidth() - 2) + 1;
            y = rand() % (world.getHeight() - 2) + 1;
            lis = new Lis(x, y, world);
        };
    }
}

void stworz_Zolwie(World& world) {
    int x, y;
    int n = rand() % 3 + 2;

    for (int i = 0; i < n; i++) {
        x = rand() % (world.getWidth() - 2) + 1;
        y = rand() % (world.getHeight() - 2) + 1;
        Zolw* zolw = new Zolw(x, y, world);
        while (!world.addOrganism(zolw, x, y)) {
            delete zolw;
            x = rand() % (world.getWidth() - 2) + 1;
            y = rand() % (world.getHeight() - 2) + 1;
            zolw = new Zolw(x, y, world);
        }
    }
}

void stworz_Antylopy(World& world) {
    int x, y;
    int n = rand() % 3 + 2;

    for (int i = 0; i < n; i++) {
        x = rand() % (world.getWidth() - 2) + 1;
        y = rand() % (world.getHeight() - 2) + 1;
        Antylopa* antylopa = new Antylopa(x, y, world);
        while (!world.addOrganism(antylopa, x, y)) {
            delete antylopa;
            x = rand() % (world.getWidth() - 2) + 1;
            y = rand() % (world.getHeight() - 2) + 1;
            antylopa = new Antylopa(x, y, world);    
        }
    }
}

void stworz_Zwierzeta(World& world) {
    stworz_Wilki(world);
    stworz_Antylopy(world);
    stworz_Lisy(world);
    stworz_Owce(world);
    stworz_Zolwie(world);
}

void stworz_Trawe(World& world) {
    int x, y;
    int n = rand() % 3 + 2;

    for (int i = 0; i < n; i++) {
        x = rand() % (world.getWidth() - 2) + 1;
        y = rand() % (world.getHeight() - 2) + 1;
        Trawa* trawa = new Trawa(x, y, world);
        while (!world.addOrganism(trawa, x, y)) {
            delete trawa;
            x = rand() % (world.getWidth() - 2) + 1;
            y = rand() % (world.getHeight() - 2) + 1;
            trawa = new Trawa(x, y, world);
        }
    }
}

void stworz_Mlecz(World& world) {
    int x, y;
    int n = rand() % 3 + 2;

    for (int i = 0; i < n; i++) {
        x = rand() % (world.getWidth() - 2) + 1;
        y = rand() % (world.getHeight() - 2) + 1;
        Mlecz* mlecz = new Mlecz(x, y, world);
        while (!world.addOrganism(mlecz, x, y)) {
            delete mlecz;
            x = rand() % (world.getWidth() - 2) + 1;
            y = rand() % (world.getHeight() - 2) + 1;
            mlecz = new Mlecz(x, y, world);
        }
    }
}

void stworz_Guarane(World& world) {
    int x, y;
    int n = rand() % 3 + 2;

    for (int i = 0; i < n; i++) {
        x = rand() % (world.getWidth() - 2) + 1;
        y = rand() % (world.getHeight() - 2) + 1;
        Guarana* guarana = new Guarana(x, y, world);
        while (!world.addOrganism(guarana, x, y))
        {
            delete guarana;
            x = rand() % (world.getWidth() - 2) + 1;
            y = rand() % (world.getHeight() - 2) + 1;
            guarana = new Guarana(x, y, world);

        }
    }
}

void stworz_WilczeJagody(World& world) {
    int x, y;
    int n = rand() % 3 + 2;

    for (int i = 0; i < n; i++) {
        x = rand() % (world.getWidth() - 2) + 1;
        y = rand() % (world.getHeight() - 2) + 1;
        WilczeJagody* wilcze_jagody = new WilczeJagody(x, y, world);
        while (!world.addOrganism(wilcze_jagody, x, y)) {
            delete wilcze_jagody;
            x = rand() % (world.getWidth() - 2) + 1;
            y = rand() % (world.getHeight() - 2) + 1;
            wilcze_jagody = new WilczeJagody(x, y, world);
        
        }
    }
}

void stworz_BarszczSosnowskiego(World& world) {
    int x, y;
    int n = rand() % 3 + 2;

    for (int i = 0; i < n; i++) {
        x = rand() % (world.getWidth() - 2) + 1;
        y = rand() % (world.getHeight() - 2) + 1;
        BarszczSosnowskiego* barszcz_sosnowskiego = new BarszczSosnowskiego(x, y, world);
        while (!world.addOrganism(barszcz_sosnowskiego, x, y)) {
            delete barszcz_sosnowskiego; 
            x = rand() % (world.getWidth() - 2) + 1;
            y = rand() % (world.getHeight() - 2) + 1;
            barszcz_sosnowskiego = new BarszczSosnowskiego(x, y, world);
        }
    }
}

void stworz_Rosliny(World& world) {
    stworz_Trawe(world);
    stworz_Mlecz(world);
    stworz_Guarane(world);
    stworz_BarszczSosnowskiego(world);
    stworz_WilczeJagody(world);
}

void stworz_Czlowieka(World& world) {
    Czlowiek* czlowiek = new Czlowiek(world.getWidth() / 2, world.getHeight() / 2, world);
    world.addOrganism(czlowiek, world.getWidth() / 2, world.getHeight() / 2);
}
void stworz_Organizmy(World& world) {
    stworz_Czlowieka(world);
    stworz_Zwierzeta(world);
    stworz_Rosliny(world);
}


int main() {
    int width, height;
    srand(time(nullptr));

    cin >> width >> height;

    World world(width, height);


    stworz_Organizmy(world);

    while (true) {
        world.makeTour();
        cin.get();
    }



}
