#pragma once

class RaceStarter
{
public:
    static void StartRace();
    static void StartCareerFreeRoam();
    static void StartSkipFERace();
    static void SetupOnlineRace();
private:
    static void InitSkipFEOnline();
};
