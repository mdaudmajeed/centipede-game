#include "Level.hpp"
#include <SFML/Graphics.hpp>
#include <iostream>
#include <array>
#include <stdexcept>

class Game {
    sf::RenderWindow window{sf::VideoMode(544,680),"Orbit Breaker",
                            sf::Style::Titlebar | sf::Style::Close};
    Level level;
    sf::Texture ship, head, body, saucer, space;
    sf::Font font;
    const sf::Color mint{78,255,222}, pink{255,93,156}, lime{195,255,71};

    void load(sf::Texture& texture, std::string file) {
        if (!texture.loadFromFile("assets/"+file+".png"))
            throw std::runtime_error("Missing asset: "+file+". Run from the project directory.");
        texture.setSmooth(true);
    }
    void image(const sf::Texture& texture, Point p, float width, float height) {
        sf::Sprite sprite(texture);
        auto size=texture.getSize();
        sprite.setOrigin(size.x/2.f,size.y/2.f);
        sprite.setScale(width/size.x,height/size.y);
        sprite.setPosition(p.x,p.y);
        window.draw(sprite);
    }
    void box(Point p,float w,float h,sf::Color color) {
        sf::RectangleShape rect({w,h});
        rect.setOrigin(w/2,h/2);
        rect.setPosition(p.x,p.y);
        rect.setFillColor(color);
        window.draw(rect);
    }
    void label(std::string value,Point p,unsigned size,sf::Color color) {
        sf::Text text(value,font,size);
        auto b=text.getLocalBounds();
        text.setOrigin(b.left+b.width/2,b.top+b.height/2);
        text.setPosition(p.x,p.y);
        text.setFillColor(color);
        window.draw(text);
    }
    void gameOver() {
        box({320,400},640,800,{3,5,20,120});
        box({320,393},536,356,{9,13,38,248});
        box({320,215},536,4,pink);
        label("GAME OVER",{320,267},52,pink);
        label(level.defeat==Defeat::Centipede ? "CENTIPEDE COLLISION" : "HULL DESTROYED",
              {320,317},18,sf::Color::White);
        box({320,345},454,1,{68,82,120});
        label("SCORE",{160,379},16,mint);
        label("WAVE",{320,379},16,mint);
        label("BEST RUN",{480,379},16,mint);
        label(std::to_string(level.score),{160,414},25,sf::Color::White);
        label(std::to_string(level.wave),{320,414},25,sf::Color::White);
        label(std::to_string(level.bestScore),{480,414},25,lime);
        box({320,486},340,46,mint);
        label("ENTER OR CLICK TO REPLAY",{320,486},19,{9,13,38});
        label("ESC TO QUIT",{320,539},16,sf::Color::White);
    }
    void overlay() {
        auto s=level.state;
        if (s==State::Playing) return;
        if (s==State::GameOver) { gameOver(); return; }
        box({320,400},550,230,{8,12,39,240});
        box({320,285},550,3,mint);
        std::string title=s==State::Ready ? "ORBIT BREAKER" : "PAUSED";
        label(title,{320,344},48,lime);
        label("ENDLESS   /   HEAD -3    BODY -1    ESC QUIT",{320,401},18,sf::Color::White);
        label("A / D   MOVE      SPACE   FIRE      P   PAUSE",{320,437},16,mint);
        label(s==State::Paused ? "P TO RESUME" : "ENTER OR CLICK TO LAUNCH",{320,483},22,sf::Color::White);
    }
    void draw() {
        window.clear();
        image(space,{320,400},640,800);

        for (int i=level.bug.count-1;i>=0;--i) {
            float size=i ? 34 : 46;
            image(i ? body : head,level.bug.segment(i),size,size);
        }
        const sf::Color violet{206,116,255}, gold{255,188,64};
        for (const auto& a:level.aliens) {
            if (a.delay>0) continue;
            Point p=a.pos;
            if (a.type==Species::Scout) image(saucer,p,64,46);
            else {
                bool tank=a.type==Species::Tank;
                auto color=tank ? gold : violet;
                for (int side:{-1,1}) {
                    box({p.x+side*24,p.y},tank?18:7,tank?42:32,color);
                    box({p.x+side*17,p.y+9},10,20,color);
                }
                box(p,38,30,color);
                box(p,32,20,{21,10,51});
                for (int eye:{-1,1}) box({p.x+eye*9,p.y},7,7,color);
                for (int i=0;i<a.hp;++i)
                    box({p.x+(i-(a.hp-1)/2.f)*11,p.y-29},8,4,color);
            }
        }
        for (auto p:level.bombs) {
            box(p,p.emp?16:10,18,p.emp?violet:pink);
            box(p,4,12,sf::Color::White);
        }
        for (auto shot:level.shots) {
            box(shot.pos,9,24,{38,255,225,65});
            box(shot.pos,4,18,mint);
        }
        for (auto p:level.pickups) {
            box(p,36,32,lime);
            label(p.source==Species::Scout ? "3X" : p.source==Species::Tank ? "SH" : "+1",p,20,{7,21,45});
        }
        auto& player=level.player;
        if (player.lives>0 && (player.shield<=0 || player.shield>1 || int(player.shield*12)%2))
            image(ship,player.pos,54,64);
        box({320,27},640,54,{5,9,30,235});
        label("SCORE "+std::to_string(level.score),{95,27},21,mint);
        label("WAVE "+std::to_string(level.wave)+"  /  "+std::to_string(level.bug.count)+" HP",{320,27},18,sf::Color::White);
        label("HULL "+std::to_string(player.lives),{555,27},21,pink);
        box({320,57},640.f*level.bug.count/Centipede::length,4,lime);
        if (level.state==State::GameOver) {
            overlay();
            window.display();
            return;
        }
        if (player.boost>0) {
            label("TRIPLE SHOT",{320,655},16,lime);
            box({320,673},player.boost*32,4,lime);
        }
        if (player.slow>0) label("SLOWED",{100,655},16,violet);
        if (player.shield>0) label("SHIELD",{540,655},16,gold);
        if (level.bug.segment(0).y>=620)
            label("CONTACT IS FATAL",{320,595},19,pink);
        else if (level.notice>0)
            label("WAVE CLEAR  +500",{320,603},24,mint);
        overlay();
        window.display();
    }
    std::array<bool,sf::Keyboard::KeyCount> down{};
    bool mouseFire=false;
    float targetX=320;
    void events() {
        sf::Event e{};
        using K=sf::Keyboard;
        while (window.pollEvent(e)) {
            if (e.type==sf::Event::Closed) window.close();
            if (e.type==sf::Event::LostFocus) {
                down.fill(false);
                mouseFire=false;
                if (level.state==State::Playing) level.pause();
            }
            if (e.type==sf::Event::MouseButtonPressed && e.mouseButton.button==sf::Mouse::Left) {
                if (level.state==State::Paused) level.pause();
                else if (level.state!=State::Playing) level.start();
                mouseFire=true;
                targetX=window.mapPixelToCoords({e.mouseButton.x,e.mouseButton.y}).x;
            }
            if (e.type==sf::Event::MouseButtonReleased && e.mouseButton.button==sf::Mouse::Left)
                mouseFire=false;
            if (e.type==sf::Event::MouseMoved && mouseFire)
                targetX=window.mapPixelToCoords({e.mouseMove.x,e.mouseMove.y}).x;
            if (e.type!=sf::Event::KeyPressed && e.type!=sf::Event::KeyReleased) continue;
            auto key=e.key.code;
            if (key==K::Unknown) continue;
            down[key]=e.type==sf::Event::KeyPressed;
            if (!down[key]) continue;
            if (key==K::Escape) window.close();
            if (key==K::P) level.pause();
            if (key==K::Enter && level.state!=State::Playing && level.state!=State::Paused)
                level.start();
        }
    }
public:
    Game() {
        window.setView(sf::View(sf::FloatRect(0,0,640,800)));
        window.setFramerateLimit(60);
        window.setKeyRepeatEnabled(false);
        load(ship,"ship"); load(body,"body"); load(head,"head");
        load(space,"space"); load(saucer,"saucer");
        if (!font.loadFromFile("assets/mono.ttf")) throw std::runtime_error("Font missing");
    }
    void run() {
        using K=sf::Keyboard;
        sf::Clock clock;
        constexpr float tick=1.f/120;
        float elapsed=0;
        while (window.isOpen()) {
            events();
            if (!window.isOpen()) break;
            elapsed+=std::min(0.1f,clock.restart().asSeconds());
            int direction=(down[K::D]||down[K::Right])-(down[K::A]||down[K::Left]);
            while (elapsed>=tick) {
                int move=direction;
                if (mouseFire && !move)
                    move=(targetX>level.player.pos.x+3)-(targetX<level.player.pos.x-3);
                level.update(tick,move,down[K::Space] || mouseFire);
                elapsed-=tick;
            }
            draw();
        }
    }
};

int main() {
    try { Game().run(); }
    catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
