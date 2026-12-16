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
    game.aliens[0].delay=0;
    game.aliens[0].pos.x=320;
    game.shots.push_back({{320,345},0});
    game.update(dt,0,false);
    assert(game.score==250 && game.pickups.size()==1);
    for (int i=0;i<270;++i) game.update(dt,0,false);
    assert(game.player.boost>0);
    game.update(dt,0,true);
    assert(game.shots.size()==3);
    game.aliens.clear();
    game.bombs.clear();
    for (int i=0;i<730;++i) game.update(dt,0,false);
    assert(game.player.boost<=0);

    game.start();
    for (int i=0;i<3;++i) {
        game.player.shield=0;
        game.bombs.push_back({game.player.pos});
        game.update(dt,0,false);
    }
    assert(game.repaired && game.player.lives==3 && game.wave==1);
    game.start();
    game.aliens.clear();
    for (int i=0;i<7000 && !game.repaired;++i) game.update(dt,0,false);
    assert(game.repaired && game.bug.count==20);

    Centipede bug;
    assert(bug.hit(bug.segment(9))==100 && bug.count==19);
    assert(bug.hit(bug.segment(0))==350 && bug.count==16);
    bug.count=2;
    bug.hit(bug.segment(0));
    assert(bug.count==0);

    game.start();
    game.aliens.clear();
    for (int wave=1;wave<=100;++wave) {
        for (int i=0;i<7;++i) {
            auto p=game.bug.segment(0);
            game.shots.push_back({{p.x,p.y+5},0});
            game.update(dt,0,false);
        }
        assert(game.wave==wave+1 && game.bug.count==20 && game.shots.empty());
    }
    game.start();
    game.bombs.push_back({game.player.pos,0,true});
    game.update(dt,0,false);
    assert(game.player.slow>0 && game.player.lives==3);
    game.pickups.push_back({game.player.pos,Species::Jammer});
    game.update(dt,0,false);
    assert(game.player.slow<=0 && game.player.lives==4);
    auto& tank=game.aliens[2];
    tank.delay=0;
    tank.pos.x=320;
    for (int i=0;i<4;++i) {
        game.shots.push_back({{320,245},0});
        game.update(dt,0,false);
        assert(tank.hp==3-i);
    }
    assert(game.pickups.size()==1 && game.bombs.size()==3);
    game.pickups.front().y=734;
    game.update(dt,0,false);
    assert(game.player.shield>5);
    std::cout<<"All checks passed including 100 consecutive waves.\n";
}
