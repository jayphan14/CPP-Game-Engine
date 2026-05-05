#include "Display.h"
#include "SingleCharacter.h"
#include "RectangleCharacter.h"
#include "BitMapCharacter.h"
#include "Engine.h"
#include <iostream>
#include <memory>
#include <curses.h>
#include <string>
#include <string_view>
#include "StraightLine.h"
#include "UserInputMovement.h"
#include "HideMovement.h"
#include "UnhideMovement.h"
#include "BounceOff.h"
#include "Battle.h"

using namespace std;

static void buildBreakout(Engine &engine)
{
    auto topBorder = make_shared<RectangleCharacter>(0, 1, 10, 0, 0, 78, 1, '-');
    auto topLeftCorner = make_shared<SingleCharacter>(0, 0, 10, 0, 0, '+');
    auto topRightCorner = make_shared<SingleCharacter>(0, 79, 10, 0, 0, '+');
    auto botLeftCorner = make_shared<SingleCharacter>(24, 0, 10, 0, 0, '+');
    auto botRightCorner = make_shared<SingleCharacter>(24, 79, 10, 0, 0, '+');
    auto botBorder = make_shared<RectangleCharacter>(24, 1, 10, 0, 0, 78, 1, '-');
    auto leftBorder = make_shared<RectangleCharacter>(1, 0, 10, 0, 0, 1, 23, '|');
    auto rightBorder = make_shared<RectangleCharacter>(1, 79, 10, 0, 0, 1, 23, '|');
    auto player = make_shared<RectangleCharacter>(22, 25, 10, 100, 10, 30, 1, '=');
    auto ball = make_shared<SingleCharacter>(20, 40, 10, 100, 2, 'o');

    player->addMovement(make_shared<UserInputMovement>());
    ball->addMovement(make_shared<StraightLine>(-1, 1, 0));

    engine.addCharacter(topBorder);
    engine.addCharacter(botBorder);
    engine.addCharacter(leftBorder);
    engine.addCharacter(rightBorder);
    engine.addCharacter(player);
    engine.addCharacter(ball);
    engine.addCharacter(topLeftCorner);
    engine.addCharacter(topRightCorner);
    engine.addCharacter(botLeftCorner);
    engine.addCharacter(botRightCorner);

    engine.addRelationship(make_shared<BounceOff>(ball, botBorder));
    engine.addRelationship(make_shared<BounceOff>(ball, topBorder));
    engine.addRelationship(make_shared<BounceOff>(ball, leftBorder));
    engine.addRelationship(make_shared<BounceOff>(ball, rightBorder));
    engine.addRelationship(make_shared<BounceOff>(ball, player));
    engine.addRelationship(make_shared<BounceOff>(ball, topLeftCorner));
    engine.addRelationship(make_shared<BounceOff>(ball, topRightCorner));
    engine.addRelationship(make_shared<BounceOff>(ball, botLeftCorner));
    engine.addRelationship(make_shared<BounceOff>(ball, botRightCorner));

    for (int col = 8; col < 72; col += 4)
    {
        for (int row = 3; row < 8; row++)
        {
            char glyph = (row % 2 == 0) ? '=' : '#';
            auto block = make_shared<RectangleCharacter>(row, col, 10, 1, 0, 4, 1, glyph);
            engine.addCharacter(block);
            engine.addRelationship(make_shared<BounceOff>(ball, block));
            engine.addRelationship(make_shared<Battle>(ball, block));
        }
    }
}

static int runSnapshot(int ticks)
{
    Engine engine(80, 25, /*headless=*/true);
    buildBreakout(engine);
    auto frame = engine.runForTicks(ticks);
    for (const auto &row : frame)
    {
        for (char c : row)
            cout << c;
        cout << '\n';
    }
    return 0;
}

static int runInteractive()
{
    initscr();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
    nodelay(stdscr, true);

    Engine engine(80, 25);
    buildBreakout(engine);
    engine.play();

    endwin();
    return 0;
}

int main(int argc, char **argv)
{
    int snapshotTicks = 0;
    for (int i = 1; i < argc; ++i)
    {
        string_view arg = argv[i];
        if (arg == "--snapshot" && i + 1 < argc)
        {
            snapshotTicks = stoi(argv[++i]);
        }
    }

    if (snapshotTicks > 0)
        return runSnapshot(snapshotTicks);
    return runInteractive();
}
