
#include "Zombie.hpp"




int main()
{
    Zombie zombie1("Stacky");
    zombie1.announce();

    Zombie* zombie2 = newZombie("Heapy");
    zombie2->announce();
    delete zombie2;

    randomChump("Random");
    return 0;
}