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
    float slow=0, shield = 0, boost = 0, cooldown = 0;

    void move(float dt, int direction) {
        pos.x = std::clamp(pos.x + direction*(slow>0 ? 200 : 410)*dt, 28.f, 612.f);
        slow -= dt;
        shield -= dt;
        boost -= dt;
        cooldown -= dt;
    }
};

class Centipede {
    // Distance along a continuous path. Each bead follows the same corners.
    float distance = 570;
public:
    static constexpr int length=20;
    int count=length;
    Point segment(int index) const {
        float d = distance - index*30;
        int row = int(d/624);
        float offset = d - row*624;
        float x = std::min(offset,580.f);
        return {row%2 ? 610-x : 30+x, 98 + row*44 + std::max(0.f,offset-580)};
    }
    void advance(float dt, int wave) { distance += dt*(155 + (length-count)*6 + std::min(wave-1,12)*10); }
    int hit(Point p) {
        for (int i=0; i<count; ++i) {
            if (p.touches(segment(i),i==0 ? 22 : 17)) {
                count=std::max(0,count-(i==0 ? 3 : 1));
                return i==0 ? 350 : 100;
            }
        }
        return 0;
    }
};

enum class Species { Scout, Jammer, Tank };
struct Bomb : Point { float drift=0; bool emp=false; };
struct Pickup : Point { Species source; };

struct Saucer {
    Species type=Species::Scout;
    int hp=1;
    Point pos{0,0};
    explicit Saucer(Species kind=Species::Scout, float wait=1) : type(kind), delay(wait) {
        hp=health();
    }
    int health() const { return type==Species::Tank ? 4 : type==Species::Jammer ? 2 : 1; }
    float radius() const { return type==Species::Tank ? 35 : 24; }
    float delay=1, velocity=0, reload=0;
    void fly(float dt, float time, float targetX, std::vector<Bomb>& bombs) {
        if (delay>0) {
            delay -= dt;
            if (delay>0) return;
            hp=health();
            float speed=type==Species::Tank ? 96 : type==Species::Jammer ? 198 : 155;
            velocity = velocity>0 ? -speed : speed;
            pos.x = velocity>0 ? -28 : 668;
            reload = 0.85f;
        }
        pos.x += velocity*dt;
        pos.y = type==Species::Tank ? 240+35*std::sin(time) :
                type==Species::Jammer ? 470+52*std::sin(time*3) : 340+65*std::sin(time*2);
        if ((reload-=dt)<=0) {
            float aim=(targetX-pos.x)*245.f/(734-pos.y);
            bombs.push_back({pos,aim,type==Species::Jammer});
            if (type==Species::Tank) {
                bombs.push_back({pos,aim-70});
                bombs.push_back({pos,aim+70});
            }
            reload=1.15f;
        }
        if (pos.x < -30 || pos.x > 670) delay=1.4f;
    }
};

struct Shot { Point pos; float drift; };
enum class State { Ready, Playing, Paused };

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
        for (auto& alien:aliens) {
            if (alien.delay>0 || !p.touches(alien.pos,alien.radius())) continue;
            if (--alien.hp==0) {
                pickups.push_back({alien.pos,alien.type});
                alien.delay=4;
                score+=250*alien.health();
            }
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
    std::vector<Saucer> aliens{Saucer{},Saucer{Species::Jammer,4},Saucer{Species::Tank,8}};
    std::vector<Shot> shots;
    std::vector<Bomb> bombs;
    std::vector<Pickup> pickups;
    float time=0;
    int score=0, wave=1;
    float notice=0;
    bool repaired=false;

    void nextWave(bool cleared) {
        repaired=!cleared;
        notice=1.5f;
        if (cleared) { ++wave; score+=500; }
        else {
            score=std::max(0,score-500);
            player=Player{};
            player.shield=3;
        }
        bug=Centipede{};
        shots.clear();
        bombs.clear();
    }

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
        notice-=dt;
        bug.advance(dt,wave);
        for (auto& alien:aliens) alien.fly(dt,time,player.pos.x,bombs);
        shots.erase(std::remove_if(shots.begin(),shots.end(),
            [&](Shot& s){return impact(s,dt);}),shots.end());
        if (!bug.count) { nextWave(true); return; }
        bombs.erase(std::remove_if(bombs.begin(),bombs.end(),[&](Bomb& p){
            p.x+=p.drift*dt;
            p.y+=245*dt;
            if (!p.touches(player.pos,24)) return p.y>810;
            if (player.shield<=0) {
                if (p.emp) player.slow=3;
                else { --player.lives; player.shield=1.5f; }
            }
            return true;
        }),bombs.end());
        pickups.erase(std::remove_if(pickups.begin(),pickups.end(),[&](Pickup& p){
            p.y+=185*dt;
            if (!p.touches(player.pos,32)) return p.y>820;
            if (p.source==Species::Scout) player.boost=6;
            if (p.source==Species::Tank) player.shield=6;
            if (p.source==Species::Jammer) {
                player.slow=0;
                player.lives=std::min(5,player.lives+1);
            }
            return true;
        }),pickups.end());
        if (!player.lives || bug.segment(0).y>=690) nextWave(false);
    }
};
