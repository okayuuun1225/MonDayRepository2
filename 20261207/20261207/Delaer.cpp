#include "Delaer.h"
#include "BlackJack.h"

bool Delaer::ShouldDrawCard() const
{
    return BlackJack::ShouldDrawCard(*this);
}
