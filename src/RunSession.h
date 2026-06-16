#pragma once

class RunSession
{
public:
    explicit RunSession(int totalRounds = 3);

    void start();

private:
    int currentRound;
    int totalRounds;

    void playRound();
    void displayRunStart() const;
    void displayRunEnd() const;
};