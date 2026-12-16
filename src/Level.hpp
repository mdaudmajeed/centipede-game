#pragma once
#include <algorithm>
#include <cmath>
#include <vector>

struct Point {
    float x, y;
    bool touches(Point other, float radius) const {
        return std::hypot(x-other.x, y-other.y) <= radius;
    }
};

struct Player {
    Point pos{320,734};
    int lives = 3;
    float shield = 0, boost = 0, cooldown = 0;

    void move(float dt, int direction) {
        pos.x = std::clamp(pos.x + direction*410*dt, 28.f, 612.f);
        shield -= dt;
        boost -= dt;
        cooldown -= dt;
    }
};

class Centipede {
    // Distance along a continuous path. Each bead follows the same corners.
    float distance = 360;
public:
    int count = 13;
    Point segment(int index) const {
        float d = distance - index*30;
        int row = int(d/624);
        float offset = d - row*624;
        float x = std::min(offset,580.f);
        return {row%2 ? 610-x : 30+x, 98 + row*44 + std::max(0.f,offset-580)};
    }
    void advance(float dt) { distance += dt*(165 + (13-count)*10); }
    int hit(Point p) {
        for (int i=0; i<count; ++i) {
            if (p.touches(segment(i),i==0 ? 22 : 17)) {
                --count;
                return i==0 ? 200 : 100;
            }
        }
        return 0;
    }
};

struct Bomb : Point { float drift=0; };

struct Saucer {
    Point pos{0,0};
    float delay=1, velocity=0, reload=0;
    void fly(float dt, float time, float targetX, std::vector<Bomb>& bombs) {
        if (delay>0) {
            delay -= dt;
            if (delay>0) return;
            velocity = velocity>0 ? -155 : 155;
            pos.x = velocity>0 ? -28 : 668;
            reload = 0.85f;
        }
        pos.x += velocity*dt;
        pos.y = 340 + 65*std::sin(time*2);
        if ((reload-=dt)<=0) {
            bombs.push_back({pos,(targetX-pos.x)*245.f/(734-pos.y)});
            reload=1.15f;
        }
        if (pos.x < -30 || pos.x > 670) delay=1.4f;
    }
};

struct Shot { Point pos; float drift; };
enum class State { Ready, Playing, Paused, Won, Lost };

class Level {
    void fire() {
        if (player.cooldown>0) return;
        Point muzzle{player.pos.x,player.pos.y-24};
        shots.push_back({muzzle,0});
        if (player.boost>0) {
            shots.push_back({muzzle,-115});
            shots.push_back({muzzle,115});
        }
        player.cooldown=player.boost>0 ? 0.19f : 0.32f;
    }
    bool impact(Shot& shot, float dt) {
        auto& p=shot.pos;
        p.x+=shot.drift*dt;
        p.y-=640*dt;
        if (p.y<50 || p.x<0 || p.x>640) return true;
        if (alien.delay<=0 && p.touches(alien.pos,26)) {
            pickups.push_back(alien.pos);
            alien.delay=3;
            score+=250;
            return true;
        }
        int points=bug.hit(p);
        score+=points;
        return points>0;
    }
public:
    State state=State::Ready;
    Player player;
    Centipede bug;
    Saucer alien;
    std::vector<Shot> shots;
    std::vector<Bomb> bombs;
    std::vector<Point> pickups;
    float time=0;
    int score=0;

    void start() { *this=Level{}; state=State::Playing; }
    void pause() {
        if (state==State::Playing) state=State::Paused;
        else if (state==State::Paused) state=State::Playing;
    }
    void update(float dt, int direction, bool shooting) {
        if (state!=State::Playing) return;
        time+=dt;
        player.move(dt,direction);
        if (shooting) fire();
        bug.advance(dt);
        alien.fly(dt,time,player.pos.x,bombs);
        shots.erase(std::remove_if(shots.begin(),shots.end(),
            [&](Shot& s){return impact(s,dt);}),shots.end());
        if (!bug.count) { state=State::Won; return; }
        bombs.erase(std::remove_if(bombs.begin(),bombs.end(),[&](Bomb& p){
            p.x+=p.drift*dt;
            p.y+=245*dt;
            if (!p.touches(player.pos,24)) return p.y>810;
            if (player.shield<=0) { --player.lives; player.shield=1.5f; }
            return true;
        }),bombs.end());
        pickups.erase(std::remove_if(pickups.begin(),pickups.end(),[&](Point& p){
            p.y+=185*dt;
            if (!p.touches(player.pos,32)) return p.y>820;
            player.boost=6;
            return true;
        }),pickups.end());
        if (!player.lives || bug.segment(0).y>=690) state=State::Lost;
    }
};
