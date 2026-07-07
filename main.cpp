#include <SFML/Graphics.hpp>
#include <random>
#include <vector>
#include <string>
//GPT reminded me why quadratics are better for ball physics than cubics.

sf::Vector2f curve(sf::Vector2f ballPos, float count, float xOffset) {
    float x = count;
    float y = -0.8 * x * x;
    if (y <= -25.f) y = -25.f;
    if (count > 0) y *= -1;
    return {xOffset, y};
}







int main() {
    sf::RenderWindow window(sf::VideoMode({700, 1280}), "SFML");
    window.setFramerateLimit(60);
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> xs(100, 600);
    std::uniform_int_distribution<> width(50, 100);
    std::vector<sf::RectangleShape> Platforms;
    std::vector<float> Sizes;
    float xv = 0.f;
    float yv = 1.3f;
    float randWidth;
    for (int i = 1; i < 20; i++) {
        randWidth = float(width(gen));
        sf::RectangleShape p;
        p.setPosition({float(xs(gen)), 60.f * i});
        p.setFillColor(sf::Color::Transparent);
        p.setOutlineColor(sf::Color::White);
        p.setOutlineThickness(5.f);
        p.setSize({randWidth, 20.f});
        Platforms.push_back(p);
        Sizes.push_back(randWidth);

    }
    sf::CircleShape ball;
    ball.setRadius(10);
    ball.setPosition({Platforms[Platforms.size() - 3].getPosition().x + 10.f, Platforms[Platforms.size() - 3].getPosition().y - 15.f});
    ball.setOrigin(ball.getGeometricCenter());

    

    //Background Graphics
    bool isDay = false;
    sf::CircleShape moon;
    moon.setRadius(40);
    moon.setPosition({40, 40});
    moon.setFillColor(sf::Color::White);
    std::vector<sf::Color> darkColors = {sf::Color::Black, sf::Color(0, 0, 139), sf::Color(153, 69, 119), sf::Color(34, 139, 34), sf::Color(1, 52, 69)};
    std::vector<sf::Color> lightColors = {sf::Color(135, 206, 250), sf::Color(255, 219, 187), sf::Color(253, 170, 72), sf::Color(255, 107, 107), sf::Color(245, 17, 23)};
    std::uniform_int_distribution<> randColor(0, 4);
    sf::Color color = darkColors[randColor(gen)];
    std::vector<sf::CircleShape> Stars;
    std::uniform_int_distribution<> randX(0, 690);
    std::uniform_int_distribution<> randY(0, 1240);
    for (int i = 0; i < 70; i++) {
        sf::CircleShape star;
        star.setFillColor(sf::Color::White);
        star.setPosition({float(randX(gen)), float(randY(gen))});
        star.setRadius(5);
        Stars.push_back(star);
    }
    //Time
    sf::Clock clock;
    sf::Time interval = sf::seconds(20.0);
    sf::Time timetracker = sf::Time::Zero;
    sf::Time flameInterval = sf::seconds(5.0);
    sf::Time flameTime = sf::Time::Zero;
    //Jumping physics
    bool inAir = false;
    bool goLeft = false;
    bool goRight = false;
    bool goUp = false;
    float count = -3.5f;
    bool isFalling = false;
    float fallingv = 0.f;
    int ballPlatform = Platforms.size() - 3;
    float xOffset = 0.f;
    sf::Vector2f ballPos;
    //game
    bool gameOver = false;
    bool gameStart = false;
    bool firstTime = true;
    bool gameWon = false;
    int level = 0;
    sf::Font font("arial.ttf");
    sf::Text overText(font);
    overText.setPosition({50, 400});
    overText.setCharacterSize(50);
    overText.setFillColor(sf::Color::Green);
    overText.setString("GAME OVER!\nPRESS S TO PLAY AGAIN");
    sf::Text winText(font);
    winText.setPosition({50, 400});
    winText.setCharacterSize(50);
    winText.setString("YOU WIN!");
    winText.setFillColor(sf::Color::Red);
    sf::Text startText(font);
    startText.setPosition({50, 400});
    startText.setCharacterSize(50);
    startText.setFillColor(sf::Color::White);
    startText.setString("PRESS S TO START\n\nUse Arrow Keys to move\n and Space to jump.");
    sf::Text levelText(font);
    levelText.setPosition({550, 50});
    levelText.setString("Level: 0");
    levelText.setCharacterSize(30);


    while (window.isOpen()) {
     while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>()) window.close();
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Escape)) window.close();
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) {
                firstTime = false;
                gameStart = true;
                if (gameOver) {
                ball.setPosition({Platforms[Platforms.size() - 3].getPosition().x + 10.f, Platforms[Platforms.size() - 3].getPosition().y - 15.f});
                yv = 1.f;
                level = 0;
                gameOver = false;
                levelText.setString("Level: " + std::to_string(level));
                }
            }

            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space)) {
                if (gameStart && !isFalling) {
                inAir = true;
                goUp = true;
                }
            }
        }
    if (!gameOver && gameStart) {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
            if (inAir) {
                goLeft = true;
                goRight = false;
                goUp = false;

            }
            if (!inAir) {
            ball.move({-3.f, 0.f});
                }
            }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
            if (inAir) {
                goRight = true;
                goLeft = false;
                goUp = false;

            }
            if (!inAir) {
                ball.move({3.f, 0.f});
            }
        }

        if (ball.getPosition().x < Platforms[ballPlatform].getPosition().x - 20 || ball.getPosition().x > Platforms[ballPlatform].getPosition().x + Sizes[ballPlatform] + 20) {
            isFalling = true;
        }
    
        for (int i = 0; i < Platforms.size(); i++) {
            Platforms[i].move({xv, yv});
        }
        if (Platforms[Platforms.size() - 1].getPosition().y >= 1200) {
            randWidth = float(width(gen));
            Platforms.erase(Platforms.begin() + Platforms.size() - 1);
            Sizes.erase(Sizes.begin() + Platforms.size() - 1);
            sf::RectangleShape p;
            p.setPosition({float(xs(gen)), -10.f});
            p.setFillColor(sf::Color::Transparent);
            p.setOutlineColor(sf::Color::White);
            p.setOutlineThickness(5.f);
            p.setSize({randWidth, 20.f});
            ballPlatform += 1;
            Platforms.insert(Platforms.begin(), p);
            Sizes.insert(Sizes.begin(), randWidth);

            }
        

        moon.move({0.5f, 0.f});
        for (int i = 0; i < Stars.size(); i++) Stars[i].move({0.5f, 0.f});
        if (!inAir && !isFalling) ball.move({xv, yv});
        timetracker += clock.restart();
        if (timetracker >= interval) {
            if (isDay == false) isDay = true;
            else isDay = false;
            if (isDay == true) {
                color = lightColors[randColor(gen)];
                moon.setFillColor(sf::Color::Yellow);
                moon.setPosition({40, 40});
            }
            else {
                color = darkColors[randColor(gen)];
                moon.setFillColor(sf::Color::White);
                moon.setPosition({40, 40});
                for (int i = 0; i < Stars.size(); i++) {
                    Stars[i].setPosition({float(randX(gen)), float(randY(gen))});
                }
            }
            timetracker -= interval;
            yv += 0.5f;
            level += 1;
            levelText.setString("Level: " + std::to_string(level));
            if (level == 20) {
                gameOver = true;
                gameWon = true;
            }

        }
        if (inAir) {
            isFalling = false;
            ballPos = ball.getPosition();
            if (goRight) ball.move(curve(ball.getPosition(), count, 3.5f));
            if (goLeft) ball.move(curve(ball.getPosition(), count, -3.5f));
            if (goUp) ball.move(curve(ball.getPosition(), count, 0.f));
            count += 0.1f;
            for (int i = 0; i < Platforms.size(); i++) {
                if (Platforms[i].getGlobalBounds().findIntersection(ball.getGlobalBounds())) {
                    if (ballPos.y < Platforms[i].getPosition().y && inAir == true) {
                        ballPlatform = i;
                        ball.setPosition({ballPos.x, Platforms[i].getPosition().y - 15});
                        inAir = false;
                        count = -3.5f;
                        goLeft = false;
                        goRight = false;

                    }
                }
            }
            if (ball.getPosition().y > 1280) {
                gameOver = true;
            }
        }
        if (isFalling) {
            ball.move({0.f, 0.5f * fallingv * fallingv});
            fallingv += 0.2f;
            for (int i = 0; i < Platforms.size(); i++) {
                if (Platforms[i].getGlobalBounds().findIntersection(ball.getGlobalBounds())) {
                    ballPlatform = i;
                    isFalling = false;
                    ball.setPosition({ball.getPosition().x, Platforms[i].getPosition().y - 15});
                    fallingv = 0.f;
                }
            }
            if (ball.getPosition().y > 1280) {
                gameOver = true;
                gameStart = false;
                fallingv = 0.f;
            }


        }
        
        

    window.clear(color);
    window.draw(ball);
    window.draw(moon);
    if (isDay == false) {
        for (int i = 0; i < Stars.size(); i++) window.draw(Stars[i]);
    }
    for (int i = 0; i < Platforms.size(); i++) window.draw(Platforms[i]);
    window.draw(levelText);
    window.display();
}
else {
    window.clear();
    if (firstTime) window.draw(startText);
    if (gameOver && !gameWon) window.draw(overText);
    if (gameWon) window.draw(winText);
    window.display();
}
    }
}
