//
// Created by hoang on 5/8/2026.
//

#include "Game.h"

#include <cmath>
#include <iostream>

#include "SFML/Graphics/CircleShape.hpp"

Game::Game()
    : window(sf::VideoMode(sf::Vector2u(3072, 1920)), "Steering Behaviors")
    , vehicle1(sf::Vector2f(100, 600))
    , vehicle2(sf::Vector2f(300, 960))
    , vehicle3(sf::Vector2f(100, 1320))
    , patrolPath_(std::vector<sf::Vector2f> {{1200.f, 700.f},
      {1900.f, 700.f},
      {1900.f, 1200.f},
      {1200.f, 1200.f}}, true)
{

    vehicles_ = {&vehicle1, &vehicle2, &vehicle3};

    // interpose demo: A and B cruise slower so the interposer can catch up
    // vehicle1.maxSpeed = 100.0f;
    // vehicle2.maxSpeed = 100.0f;
    // vehicle3.maxSpeed = 120.0f;
    vehicle2.steeringBehaviors.setPath(&patrolPath_);

    // path following demo: slower so it turns tighter at the corners
    // vehicle2.maxSpeed = 150.0f;

    // offset pursuit demo: follower needs to be faster than the leader to keep up
    vehicle1.maxSpeed = 150.0f;
    vehicle2.maxSpeed = 100.0f;
    vehicle3.maxSpeed = 150.0f;

    // big flock demo
    spawnFlock(40);

    // spawnObstacles(3);

    // hide demo: one big obstacle in the middle of the window
    auto bigObstacle = std::make_unique<Obstacle>(200.0f);
    bigObstacle->setPosition(sf::Vector2f(1536.0f, 960.0f));
    obstacles.push_back(std::move(bigObstacle));

    walls.push_back(std::make_unique<Wall>(
    sf::Vector2f(1200.0f, 700.0f),
    sf::Vector2f(1500.0f, 600.0f)
));

    walls.push_back(std::make_unique<Wall>(
        sf::Vector2f(1500.0f, 600.0f),
        sf::Vector2f(1800.0f, 750.0f)
    ));

    walls.push_back(std::make_unique<Wall>(
        sf::Vector2f(1800.0f, 750.0f),
        sf::Vector2f(1600.0f, 1050.0f)
    ));

    walls.push_back(std::make_unique<Wall>(
        sf::Vector2f(1600.0f, 1050.0f),
        sf::Vector2f(1200.0f, 700.0f)
    ));
}

void Game::run()
{
    while (window.isOpen())
    {
        processEvents();
        update();
        render();
    }
}

void Game::processEvents()
{
    while ( const std::optional event = window.pollEvent() )
    {
        if (event->is<sf::Event::Closed>())
            window.close();

        if (const auto* resizedEvent = event->getIf<sf::Event::Resized>())
        {
            sf::FloatRect visibleArea(sf::Vector2f(0, 0), sf::Vector2f(resizedEvent->size.x, resizedEvent->size.y));
            window.setView(sf::View(visibleArea));
        }
    }
}

void Game::update()
{

    // for mouse as target
    float dt = clock.restart().asSeconds();
    sf::Vector2f target = sf::Vector2f(sf::Mouse::getPosition(window));

    /** Seek **/
    sf::Vector2f seekForce1 = vehicle1.steeringBehaviors.seek(target);
    // vehicle1.update(dt, seekForce1, window.getSize());

    /** Flee **/
    // sf::Vector2f fleeForce1 = vehicle1.steeringBehaviors.flee(target);
    // vehicle1.update(dt, fleeForce1, window.getSize());

    // /** Arrival **/
    // sf::Vector2f arrivalForce1 = vehicle1.steeringBehaviors.arrive(target);
    // vehicle1.update(dt, arrivalForce1, window.getSize());

    /** Pursuit and Evade **/
    // sf::Vector2f pursuitForce1 = vehicle1.steeringBehaviors.pursuit(vehicle2);
    // vehicle1.update(dt, pursuitForce1, window.getSize());

    /** Wander **/
    // sf::Vector2f wanderForce1 = vehicle1.steeringBehaviors.wander();
    // vehicle1.update(dt, wanderForce1, window.getSize());

    /** Wall Avoidance **/
    // sf::Vector2f wallAvoidanceForce1 = vehicle1.steeringBehaviors.wallAvoidance(walls);
    // vehicle1.update(dt, wallAvoidanceForce1 + seekForce1, window.getSize());

    /** Obstacles Avoidance **/
    // sf::Vector2f obstacleAvoidanceForce1 = vehicle1.steeringBehaviors.obstacleAvoidance(obstacles);
    // vehicle1.update(dt, obstacleAvoidanceForce1 + seekForce1, window.getSize());

    /** Interpose **/
    // vehicle1 and vehicle2 fly parallel, left to right, each on its own fixed lane (y)
    // seeking a point a bit ahead on the same lane keeps them flying straight
    // sf::Vector2f laneForceA = vehicle1.steeringBehaviors.seek(sf::Vector2f(vehicle1.position.x + 300.0f, 600.0f));
    // vehicle1.update(dt, laneForceA, window.getSize());
    //
    // sf::Vector2f laneForceB = vehicle2.steeringBehaviors.seek(sf::Vector2f(vehicle2.position.x + 300.0f, 1300.0f));
    // vehicle2.update(dt, laneForceB, window.getSize());
    //
    // // vehicle3 tries to stay between them
    // sf::Vector2f interposeForce3 = vehicle3.steeringBehaviors.interpose(vehicle1, vehicle2);
    // vehicle3.update(dt, interposeForce3, window.getSize());

    /** Hide **/
    // vehicle2 is the hunter and follows the mouse, vehicle1 hides from it behind obstacles
    // sf::Vector2f hunterForce = vehicle2.steeringBehaviors.seek(target);
    // vehicle2.update(dt, hunterForce, window.getSize());
    //
    // sf::Vector2f hideForce1 = vehicle1.steeringBehaviors.hide(vehicle2, obstacles);
    // vehicle1.update(dt, hideForce1, window.getSize());

    /** Path Following **/
    // vehicle2 has patrolPath_ set in the constructor
    // sf::Vector2f pathForce2 = vehicle2.steeringBehaviors.followPath();
    // vehicle2.update(dt, pathForce2, window.getSize());

    /** Offset Pursuit **/
    // vehicle2 is the leader and flies straight left to right along y = 960
    // sf::Vector2f leaderForce = vehicle2.steeringBehaviors.followPath();
    // sf::Vector2f leaderForce = vehicle2.steeringBehaviors.wander();
    // sf::Vector2f leaderForce = vehicle2.steeringBehaviors.seek(sf::Vector2f(vehicle2.position.x + 300.0f, 960.0f));
    // vehicle2.update(dt, leaderForce, window.getSize());
    //
    // // wingmen: a little behind the leader, one on each side
    // // (local space: x = forward/back, y = side)
    // sf::Vector2f leftOffset(-150.f, -150.f);
    // sf::Vector2f rightOffset(-150.f, 150.f);
    //
    // sf::Vector2f leftWingForce = vehicle1.steeringBehaviors.offsetPursuit(vehicle2, leftOffset);
    // vehicle1.update(dt, leftWingForce, window.getSize());
    //
    // sf::Vector2f rightWingForce = vehicle3.steeringBehaviors.offsetPursuit(vehicle2, rightOffset);
    // vehicle3.update(dt, rightWingForce, window.getSize());

    /** Big Flock **/
    // compute every force first, then move everyone,
    // so no vehicle reacts to a neighbor that already moved this frame
    std::vector<sf::Vector2f> flockForces;
    flockForces.reserve(flockPtrs_.size());
    for (Vehicle* v : flockPtrs_)
        flockForces.push_back(v->steeringBehaviors.flock(flockPtrs_));

    for (std::size_t i = 0; i < flockPtrs_.size(); ++i)
        flockPtrs_[i]->update(dt, flockForces[i], window.getSize());

    /** Flocking **/
    // sf::Vector2f flockForce1 = vehicle1.steeringBehaviors.flock(vehicles_);
    // vehicle1.update(dt, flockForce1, window.getSize());
    //
    // sf::Vector2f flockForce2 = vehicle2.steeringBehaviors.flock(vehicles_);
    // vehicle2.update(dt, flockForce2, window.getSize());
    //
    // sf::Vector2f flockForce3 = vehicle3.steeringBehaviors.flock(vehicles_);
    // vehicle3.update(dt, flockForce3, window.getSize());
}

void Game::render()
{
    window.clear(sf::Color::Black);
    // vehicle1.render(window);
    // vehicle2.render(window);
    // vehicle3.render(window);

    // big flock demo
    for (Vehicle* v : flockPtrs_)
        v->render(window);

    // draw patrol path waypoints
    // for (const auto& point : patrolPath_.waypoints_)
    // {
    //     sf::CircleShape marker(8.f);
    //     marker.setFillColor(sf::Color::Red);
    //     marker.setOrigin(sf::Vector2f(8.f, 8.f)); // center the circle on the point
    //     marker.setPosition(point);
    //     window.draw(marker);
    // }

    // drawing obst
    // for (const auto& obstacle : obstacles)
    // {
    //     obstacle->render(window);
    // }


    // for (auto& wall : walls)
    // {
    //     wall->render(window);
    // }

    window.display();
}

void Game::spawnFlock(int amount)
{
    sf::Vector2u size = window.getSize();

    for (int i = 0; i < amount; ++i)
    {
        sf::Vector2f pos(randomInRange(0.0f, static_cast<float>(size.x)),
                         randomInRange(0.0f, static_cast<float>(size.y)));
        auto v = std::make_unique<Vehicle>(pos);

        // slower so they don't zip across the screen and wrap before you can see the flocking
        v->maxSpeed = 150.0f;

        // start moving in a random direction so they don't all sit still at first
        float angle = randomInRange(0.0f, 6.2831853f);
        v->velocity = sf::Vector2f(std::cos(angle), std::sin(angle)) * (v->maxSpeed * 0.5f);

        // flock tuning (defaults are tuned for 3 vehicles)
        v->steeringBehaviors.neighborRadius = 400.0f;   // see more neighbors so groups actually form
        v->steeringBehaviors.cohesionWeight = 1.0f;     // pull toward the group harder (was 0.4)
        v->steeringBehaviors.alignmentWeight = 40.0f;   // turn together more, school-like (was 15)
        v->steeringBehaviors.separationWeight = 4000.0f; // push apart harder so the clump doesn't overlap (was 2000)

        flockPtrs_.push_back(v.get());
        flock_.push_back(std::move(v));
    }
}

void Game::spawnObstacles(int amount)
{
    for (int i = 0; i < amount; i++)
    {
        auto obstacle = std::make_unique<Obstacle>(randomInRange(50.0f, 200.0f));
        float posX = randomInRange(0, 1920);
        float posY = randomInRange(0, 1080);
        obstacle->setPosition(sf::Vector2f(posX, posY));
        obstacles.push_back(std::move(obstacle));
    }
}
