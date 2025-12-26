#include <SFML/Graphics.hpp>
#include <cmath>

constexpr float WINDOW_WIDTH  = 800.f;
constexpr float WINDOW_HEIGHT = 600.f;

constexpr float PADDLE_WIDTH  = 15.f;
constexpr float PADDLE_HEIGHT = 100.f;
constexpr float BALL_RADIUS   = 8.f;

constexpr float PADDLE_SPEED  = 500.f;
constexpr float BALL_SPEED    = 420.f;

int main()
{
    sf::RenderWindow window(
        sf::VideoMode({ (unsigned)WINDOW_WIDTH, (unsigned)WINDOW_HEIGHT }),
        "Pong AI Test"
    );
    window.setFramerateLimit(60);

    sf::RectangleShape player({ PADDLE_WIDTH, PADDLE_HEIGHT });
    player.setPosition(sf::Vector2f(30.f, WINDOW_HEIGHT / 2.f - PADDLE_HEIGHT / 2.f));

    sf::RectangleShape ai({ PADDLE_WIDTH, PADDLE_HEIGHT });
    ai.setPosition(sf::Vector2f(WINDOW_WIDTH - 45.f, WINDOW_HEIGHT / 2.f - PADDLE_HEIGHT / 2.f));

    sf::CircleShape ball(BALL_RADIUS);
    ball.setOrigin({ BALL_RADIUS, BALL_RADIUS });
    ball.setPosition({ WINDOW_WIDTH / 2.f, WINDOW_HEIGHT / 2.f });

    sf::Vector2f ballVelocity{
        -BALL_SPEED,
        BALL_SPEED * 0.75f
    };

    sf::Clock clock;

    while (window.isOpen())
    {
        while (const auto event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        float dt = clock.restart().asSeconds();

        // Player
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W) &&
            player.getPosition().y > 0.f)
        {
            player.move({ 0.f, -PADDLE_SPEED * dt });
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S) &&
            player.getPosition().y + PADDLE_HEIGHT < WINDOW_HEIGHT)
        {
            player.move({ 0.f, PADDLE_SPEED * dt });
        }

        // AI
        float aiCenter = ai.getPosition().y + PADDLE_HEIGHT / 2.f;
        float ballY    = ball.getPosition().y;

        if (ballY < aiCenter)
            ai.move({ 0.f, -PADDLE_SPEED * 0.9f * dt });
        else
            ai.move({ 0.f,  PADDLE_SPEED * 0.9f * dt });

        // Clamp AI
        if (ai.getPosition().y < 0.f)
            ai.setPosition(sf::Vector2f(ai.getPosition().x, 0.f));
        if (ai.getPosition().y + PADDLE_HEIGHT > WINDOW_HEIGHT)
            ai.setPosition(sf::Vector2f(ai.getPosition().x, WINDOW_HEIGHT - PADDLE_HEIGHT));


        ball.move(ballVelocity * dt);


        if (ball.getPosition().y - BALL_RADIUS <= 0.f ||
            ball.getPosition().y + BALL_RADIUS >= WINDOW_HEIGHT)
        {
            ballVelocity.y *= -1.f;
        }


        if (ball.getGlobalBounds().findIntersection(player.getGlobalBounds()) ||
            ball.getGlobalBounds().findIntersection(ai.getGlobalBounds()))
        {
            ballVelocity.x *= -1.f;

            ballVelocity *= 1.03f;
        }

        if (ball.getPosition().x < 0.f || ball.getPosition().x > WINDOW_WIDTH)
        {
            ball.setPosition({ WINDOW_WIDTH / 2.f, WINDOW_HEIGHT / 2.f });
            ballVelocity = {
                (ballVelocity.x > 0 ? -BALL_SPEED : BALL_SPEED),
                BALL_SPEED * 0.75f
            };
        }

        window.clear(sf::Color::Black);
        window.draw(player);
        window.draw(ai);
        window.draw(ball);
        window.display();
    }

    return 0;
}
