#include <SFML/Graphics.hpp>
#include<SFML/Audio.hpp>
#include<SFML/Network.hpp>
#include<SFML/System.hpp>
#include<SFML/Window.hpp>
#include<SFML/Graphics.hpp>
#include<ctime>
#include<iostream>
#include <vector>
#include<sstream>
#include <fstream>
#include <ios>
#include<regex>
#include<algorithm>

#ifndef GAME_H
#define GAME_H

// Whole structered was taken from https://www.youtube.com/watch?v=BySDfVNljG8&list=PL6xSOsbVA1eb_QqMTTcql_3PdOiE928up
//

class game {
private:
    //Window settings
    sf::VideoMode videomode;
    sf::RenderWindow* window;
    // Event catch
    sf::Event event;
    //Font and user interface elements
    sf::Text title;
    sf::Font font;
    sf::RectangleShape PlayButton;
    sf::RectangleShape ScoresButton;
    sf::RectangleShape exitButton;
    sf::Text PlayButtonText;
    sf::Text ScoreButtonText;
    sf::Text ExitButtonText;
    sf::Text test;
    //Mouse position
    sf::Vector2i mosPosWindow;
    sf::Vector2f mousePosView;
    // Words object
    sf::Text word;
    std::vector<sf::Text> Words;
    float WordsSpawnTimer;
    int maxWords;
    //Variables
    bool scoreMenu;
    int Health;
    int Points;
    float wordSpawnTimer;
    float wordSpawnTimerMax;
    bool endGame;
    sf::Text score;
    std::vector<std::string> wordPool;
    bool originalFont;
    sf::Text shortCuts;
    //Inputs
    sf::Text playerText;
    sf::String playerInput;
    bool keyHeld;
    //Score Table variables
    std::vector<sf::Text> scoreTable;
    sf::Text scoreRaw;
    sf::RectangleShape exitButtonScoreTable;
    sf::Text exitButtonScoreTableText;
    //Initialazation of variables
    void initWindow();
    void initVariables();
    void initFont();
    void initText();
    void initButtons();
    void initWords();
    void initWordsPool();
    void initScoreTable();
public:
    // Constructors and Decunstructor
    game();
    ~game();
    //Accesors
    const bool running() const;
//Functions
    static bool sort_function (std::string p, std::string q);
    void writeScore(sf::String scoreName);
    void spawnWords();
    void pollEvents();
    //update
    void updateExitButtonScoreTable();
    void killWords(sf::String& word);
    void updateScore();
    void updateWords();
    void updateTest();
    void updateMousePosition();
    void updateGui();
    void updateInput();
    //render
    void renderShortCuts(sf::RenderTarget& target);
    void renderScoreTable(sf::RenderTarget& target);
    void renderInput(sf::RenderTarget& target);
    void renderScore(sf::RenderTarget& target);
    void RenderWords(sf::RenderTarget& target);
    void renderGui(sf::RenderTarget* target);
    void update();
    void render();
};



#endif //GAME_H
