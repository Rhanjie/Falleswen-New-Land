#ifndef FALLESWEN_DELTATIME_H
#define FALLESWEN_DELTATIME_H

#include <SFML/System/Clock.hpp>

class DeltaTime {
public:
    void update();

    static int getFps();
    static float getDt();
    static double GetElapsedTime(void);

    DeltaTime(const DeltaTime&) = delete;
    DeltaTime& operator = (const DeltaTime&) = delete;

    static DeltaTime& get();

private:
    sf::Clock fpsClock;
    sf::Clock deltaClock;
    sf::Clock Clock;

    unsigned int frame = 0;
    unsigned int fps   = 0;
    float deltaTime    = 0;
    double ElapsedTime = 0.0f;

    DeltaTime() {}
   ~DeltaTime() {}
};

#endif //FALLESWEN_DELTATIME_H
