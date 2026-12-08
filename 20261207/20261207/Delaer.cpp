#include "Delaer.h"
#include "Config.h"

bool Delaer::ShouldDrawCard() const
{
    return GetTotalPoint() <= Config::DEALER_DRAW_LIMIT;
}
