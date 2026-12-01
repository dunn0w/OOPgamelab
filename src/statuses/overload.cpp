#include "overload.h"
void Overload::onTurnStart(Robot&){}
void Overload::onTurnEnd(Robot&){}
void Overload::absorb(Status&){}
int  Overload::absorbDamage(int in){return in;}
bool Overload::isExpired() const {return false;}
std::string Overload::getName() const {return "Overload";}