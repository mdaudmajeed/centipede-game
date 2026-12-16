#include "Level.hpp"
#include <cassert>
#include <iostream>

int main() {
    constexpr float dt=1.f/120;
    Level game;
    game.start();
    game.pause();
    game.update(dt,1,true);
    assert(game.time==0 && game.shots.empty());
    game.pause();
    for (int i=0;i<240;++i) game.update(dt,-1,false);
    assert(game.player.pos.x==28 && game.bug.segment(0).y==142);
    assert(game.bug.segment(0).x < 610);

    game.start();
    game.alien.delay=0;
    game.alien.pos.x=320;
    game.shots.push_back({{320,345},0});
    game.update(dt,0,false);
    assert(game.score==250 && game.pickups.size()==1);
    for (int i=0;i<270;++i) game.update(dt,0,false);
    assert(game.player.boost>0);
    game.update(dt,0,true);
    assert(game.shots.size()==3);
    game.alien.delay=100;
    game.bombs.clear();
    for (int i=0;i<730;++i) game.update(dt,0,false);
    assert(game.player.boost<=0);

    game.start();
    for (int i=0;i<3;++i) {
        game.player.shield=0;
        game.bombs.push_back({game.player.pos});
        game.update(dt,0,false);
    }
    assert(game.state==State::Lost && game.player.lives==0);
    game.start();
    game.alien.delay=100;
    for (int i=0;i<7000;++i) game.update(dt,0,false);
    assert(game.state==State::Lost && game.player.lives==3);

    game.start();
    for (int i=0;i<7000 && game.state==State::Playing;++i)
        game.update(dt, (i/120)%4<2 ? 1 : -1,true);
    assert(game.state==State::Won && game.score>=1300);
    std::cout<<"Level checks passed in "<<game.time<<" seconds of simulated play\n";
}
