#include "QuickGame.h"
#include "../SimTypes.h"

class CareerGame : public QuickGame
{
public:
    CareerGame(Sim::Param params);
    virtual ~CareerGame();
    static Sim::IActivity* Construct(Sim::Param params);
};

CareerGame::CareerGame(Sim::Param params) : QuickGame(params) {}
CareerGame::~CareerGame() {}

Sim::IActivity* CareerGame::Construct(Sim::Param params)
{
    return new CareerGame(params);
}

Sim::IActivity::Prototype _CareerGame(UCrc32("CareerGame"),&CareerGame::Construct);
