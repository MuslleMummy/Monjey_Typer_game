#include "game.h"

void game::initWindow() {
    this->videomode = sf::VideoMode(800,600);
    this->window = new sf::RenderWindow(this->videomode,"Monkey_typer",sf::Style::Close | sf::Style::Titlebar);
    this->window->setFramerateLimit(60);
}

void game::initVariables() {
    this->endGame=true;
    this->maxWords =100;
    this->wordSpawnTimerMax=180.f;
    this->wordSpawnTimer=this->wordSpawnTimerMax;
    this->Health = 10;
    this->Points = 0;
    this->keyHeld =false;
    this->scoreMenu=false;
    this->exitButtonScoreTable.setSize(sf::Vector2f(70,50));
    this->exitButtonScoreTable.setFillColor(sf::Color::Red);
    this->originalFont = true;
}
void game::initFont() {
    if(this->font.loadFromFile("C:\\Users\\Gkek\\CLionProjects\\untitled16\\Fonts\\Pixellettersfull.ttf")) {
        std::cout<<"ERROR::GAME::INITFONTS::COULD NOT LOAD FONT"<<"\n";
    }
}
void game::initText() {
    this->title.setFont(this->font);
    this->title.setFillColor(sf::Color::White);
    this->title.setString("Monkey Typer v0.001");
    this->title.setPosition(sf::Vector2f(280,40));
    //Buttons Text
    this->PlayButtonText.setFont(this->font);
    this->PlayButtonText.setFillColor(sf::Color::White);
    this->PlayButtonText.setCharacterSize(42);
    this->PlayButtonText.setString("Play");
    this->PlayButtonText.setPosition(this->PlayButton.getPosition()+sf::Vector2f(93,4));
    this->ExitButtonText.setFont(this->font);
    this->ExitButtonText.setFillColor(sf::Color::White);
    this->ExitButtonText.setCharacterSize(42);
    this->ExitButtonText.setString("Exit");
    this->ExitButtonText.setPosition(this->exitButton.getPosition()+sf::Vector2f(93,4));
    this->ScoreButtonText.setFont(this->font);
    this->ScoreButtonText.setFillColor(sf::Color::White);
    this->ScoreButtonText.setCharacterSize(42);
    this->ScoreButtonText.setString("Score");
    this->ScoreButtonText.setPosition(this->ScoresButton.getPosition()+sf::Vector2f(90,4));
    this->test.setCharacterSize(64);
    this->test.setFillColor(sf::Color::White);
    this->test.setFont(this->font);
    this->test.setString("Sample Text");
    this->score.setFont(font);
    this->score.setCharacterSize(32);
    this->score.setColor(sf::Color::Green);
    this->playerText.setFont(font);
    this->playerText.setCharacterSize(28);
    this->playerText.setColor(sf::Color::Yellow);
    this->playerText.setPosition(0,550);
    this->playerText.setString("Input: "+playerInput);
    this->scoreRaw.setFont(font);
    this->scoreRaw.setCharacterSize(32);
    this->scoreRaw.setPosition(sf::Vector2f(240,0));
    this->scoreRaw.setColor(sf::Color::Yellow);
    this->exitButtonScoreTableText.setFont(this->font);
    this->exitButtonScoreTableText.setFillColor(sf::Color::White);
    this->exitButtonScoreTableText.setCharacterSize(32);
    this->exitButtonScoreTableText.setString("Exit");
    this->exitButtonScoreTableText.setPosition(sf::Vector2f(13,0));
    this->shortCuts.setFont(font);
    this->shortCuts.setCharacterSize(20);
    this->shortCuts.setString("Press 'F1' to increase words,'F2' to decrese words,'F3' to change font");
    this->shortCuts.setPosition(sf::Vector2f(-this->shortCuts.getGlobalBounds().width+this->window->getSize().x,this->window->getSize().y-this->shortCuts.getGlobalBounds().height*2));
}

void game::initButtons() {
    this->PlayButton.setPosition(sf::Vector2f(280,100));
    this->PlayButton.setSize(sf::Vector2f(245,70));
    this->ScoresButton.setPosition(sf::Vector2f(280,200));
    this->ScoresButton.setSize(sf::Vector2f(240,70));
    this->exitButton.setPosition(sf::Vector2f(280,300));
    this->exitButton.setSize(sf::Vector2f(240,70));
}

void game::initWords() {
    this->word.setFont(this->font);
    this->word.setCharacterSize(24);
    this->word.setColor(sf::Color::White);
}

void game::initWordsPool() {
    std::ifstream wordsStream("C:\\Users\\Gkek\\CLionProjects\\untitled16\\WordsPool.txt");
    std::string line;
    if(!wordsStream.is_open()) {
        std::cout<<"ERROR::InitWordsPool Function::File WordsPool.txt Cant be loaded";
    }
    while(std::getline(wordsStream,line)) {
        this->wordPool.push_back(line);
    }
}

game::game() {
    this->initWindow();
    this->initFont();
    this->initButtons();
    this->initText();
    this->initVariables();
    this->initWords();
    this->initScoreTable();
    this->initWordsPool();
}

game::~game() {
    delete this->window;
}

const bool game::running() const {
    return this->window->isOpen();

}

bool game::sort_function(std::string p, std::string q) {
    // regex expression
    std::regex r("[0-9]+$");
    std::string p2,q2;
    int p1,q1;
    //How to convert string to int https://www.freecodecamp.org/news/string-to-int-in-c-how-to-convert-a-string-to-an-integer-example/
    std::smatch m;
    std::smatch m1;
    std::regex_search(q,m,r);
    for (std::string x: m) {
        q2+=x;
    }
    q1= stoi(q2);
    std::regex_search(p,m1,r);
    for (std::string x: m1) {
        p2+=x;
    }
    p1= stoi(p2);
    return p1>q1;
}

void game::writeScore(sf::String scoreName) {
    std::string scoreName1 = scoreName;
    // https://stackoverflow.com/questions/10071137/appending-a-new-line-in-a-filelog-file-in-c how to add line instead of rewrite it
    std::fstream ScoreRecord("ScoreTable.txt", std::ios::app);
    ScoreRecord<<"ScoreName: \""+scoreName1+"\" Points: "+std::to_string(this->Points)<<"\n";
    ScoreRecord.close();
}

void game::spawnWords() {
//Randomize enemy type
int type =rand()%wordPool.size();
    this->word.setString(wordPool[type]);
    word.setPosition(sf::Vector2f(-this->word.getLocalBounds().width-40
       ,static_cast<float>(rand()%static_cast<int>(this->window->getSize().y-50))));
for (int i = 0; i < Words.size(); ++i) {
    if(Words.size()>=1&&Words[i].getGlobalBounds().contains(word.getPosition())){
        word.move(-Words[i].getGlobalBounds().width,0.f);}
}
    this->Words.push_back(word);
}

void game::updateWords() {
    if(this->maxWords>this->Words.size()) {
        if(this->wordSpawnTimer>=this->wordSpawnTimerMax) {
            this->spawnWords();
            this->wordSpawnTimer = 0.f;
        }else
            this->wordSpawnTimer+= 1.f;
    }
    for(int i = 0 ;i<this->Words.size();i++) {
        this->Words[i].move(0.5f,0.f);
        if(this->Words[i].getGlobalBounds().left>=800) {
            this->Words.erase(this->Words.begin()+i);
            if(!this->endGame) {
                this->Health = this->Health-1;
            }
        }
    }
}

void game::updateTest() {
    this->test.setPosition(this->test.getPosition()+sf::Vector2f(5,0));
    if(test.getGlobalBounds().left>=800) {
        test.setPosition(sf::Vector2f(-this->test.getLocalBounds().width
            ,static_cast<float>(rand()%static_cast<int>(this->window->getSize().y))));
    }
}


void game::updateMousePosition() {
    this->mosPosWindow = sf::Mouse::getPosition(*this->window);
    this->mousePosView = this->window->mapPixelToCoords(this->mosPosWindow);
}

void game::updateGui() {
    bool Action =false;
    if(sf::Mouse::isButtonPressed(sf::Mouse::Left)) {
        Action = true;
    }
    if(this->PlayButton.getGlobalBounds().contains(this->mousePosView)) {
        this->PlayButton.setFillColor(sf::Color::Yellow);
        if(Action == true) {
            this->endGame=false;
            Words.clear();
        }
    }else {
        this->PlayButton.setFillColor(sf::Color::Green);
    }    if(this->ScoresButton.getGlobalBounds().contains(this->mousePosView)) {
        this->ScoresButton.setFillColor(sf::Color::Yellow);
        if(Action == true) {
            this->scoreMenu = true;
        }
    }else {
        this->ScoresButton.setFillColor(sf::Color::Blue);
    }    if(this->exitButton.getGlobalBounds().contains(this->mousePosView)) {
        this->exitButton.setFillColor(sf::Color::Yellow);
        if(Action == true) {
            this->window->close();
        }
    }else {
        this->exitButton.setFillColor(sf::Color::Red);
    }
}

void game::updateInput() {
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Enter)&&keyHeld==false) {
            this->keyHeld=true;
            if(Health<=0){
                this->writeScore(playerInput);
                this->endGame = true;
                this->Health=10;
                this->Points=0;
                this->playerInput.clear();
                this->wordSpawnTimerMax=180;
                this->scoreTable.clear();
                this->scoreRaw.setPosition(sf::Vector2f(240,0));
                this->initScoreTable();
            }else {
                killWords(playerInput);
            }
        }
        if (event.type == sf::Event::TextEntered&&keyHeld==false)
        {
            this->keyHeld=true;
            if(sf::Keyboard::isKeyPressed(sf::Keyboard::Backspace)) {
                if(playerInput.getSize()>=1) {
                    playerInput.erase(playerInput.getSize()-1,1);
                }
            }else {
                if(!sf::Keyboard::isKeyPressed(sf::Keyboard::Enter)) {
                    playerInput +=event.text.unicode;
                }
            }
        }
    playerText.setString("Input: "+playerInput);
    if(event.type ==sf::Event::KeyReleased){keyHeld = false;}
    if(Health<=0) {
        this->playerText.setString("Input ScoreName: "+playerInput);
    }
}

void game::renderShortCuts(sf::RenderTarget &target) {
    target.draw(this->shortCuts);
}


void game::initScoreTable() {
    // https://stackoverflow.com/questions/27238791/sorting-data-from-text-file How to sort data from file
    std::ifstream scoreTable("ScoreTable.txt");
    std::string line;
    std::vector<std::string> raws;
    while(std::getline(scoreTable, line)) {
        if(!line.empty()) {
            raws.push_back(line);
        }
    }
    std::sort(raws.begin(),raws.end(),sort_function);
    for (auto raw: raws) {
        this->scoreRaw.setString(raw);
        this->scoreRaw.setPosition(sf::Vector2f(this->scoreRaw.getPosition().x,this->scoreRaw.getPosition().y+30));
        this->scoreTable.push_back(scoreRaw);
        std::cout<<raw;
    }
    scoreTable.close();
}

void game::renderScoreTable(sf::RenderTarget &target) {
    for (auto &e: this->scoreTable) {
        target.draw(e);
    }
    target.draw(this->exitButtonScoreTable);
    target.draw(this->exitButtonScoreTableText);
}

void game::renderInput(sf::RenderTarget &target) {
    target.draw(playerText);
}

void game::renderScore(sf::RenderTarget& target) {
target.draw(this->score);
}

void game::RenderWords(sf::RenderTarget &target) {
    for (auto &e: this->Words) {
        target.draw(e);
    }
}

void game::renderGui(sf::RenderTarget* target) {
    target->draw(this->title);
    target->draw(this->PlayButton);
    target->draw(this->ScoresButton);
    target->draw(this->exitButton);
    target->draw(this->PlayButtonText);
    target->draw(this->ScoreButtonText);
    target->draw(this->ExitButtonText);
}

void game::pollEvents() {
    while(this->window->pollEvent(this->event)) {
        switch(this->event.type) {
            case sf::Event::Closed:
                this->window->close();
            break;
            case sf::Event::KeyPressed:
                if(this->event.key.code== sf::Keyboard::Escape) {
                    this->window->close();
                }
            if(this->event.key.code == sf::Keyboard::F1&&this->word.getCharacterSize()<48.f) {
                this->word.setCharacterSize(word.getCharacterSize()+2.f);
            }if(this->event.key.code == sf::Keyboard::F2&&this->word.getCharacterSize()>12.f) {
                this->word.setCharacterSize(word.getCharacterSize()-2.f);
            }if(this->event.key.code == sf::Keyboard::F3) {
                if(originalFont) {
                    this->originalFont = false;
                    this->font.loadFromFile("Fonts/Roboto-Bold.ttf");
                }else {
                    this->originalFont = true;
                    this->font.loadFromFile("Fonts/Pixellettersfull.ttf");
                }
                this->initText();
            }
            break;
        }
    }
}

void game::updateExitButtonScoreTable() {
    bool Action =false;
    if(sf::Mouse::isButtonPressed(sf::Mouse::Left)) {
        Action = true;
    }
    if(this->exitButtonScoreTable.getGlobalBounds().contains(this->mousePosView)) {
        this->exitButtonScoreTable.setFillColor(sf::Color::Yellow);
        if(Action == true) {
            this->scoreMenu=false;
        }
    }else {
        this->exitButtonScoreTable.setFillColor(sf::Color::Red);
    }
}

void game::killWords(sf::String& word) {
    for (int i = 0; i < Words.size(); ++i) {
        if(Words[i].getString()==word) {
            Words.erase(Words.begin()+i);
            this->Points += word.getSize();
            word.clear();
            if(wordSpawnTimerMax>70.f) {
                this->wordSpawnTimerMax = wordSpawnTimerMax-10.f;
            }else{ this->wordSpawnTimerMax=70.f;}
            std::cout<<"MaxSpawnTimer: "<<wordSpawnTimerMax;
            break;
        }
        if(word == "end") {
            this->Health=0;
        }
    }
}

void game::updateScore() {
    std::stringstream ss;
    ss<<"Points: " << this->Points<<"\n"<<"Health: "<<this->Health ;
    this->score.setString(ss.str());
}

void game::update() {
    this->pollEvents();
    this->updateWords();
    if(!this->endGame&&!this->scoreMenu) {
        this->updateScore();
        this->updateInput();
    }if(this->endGame){
        this->updateMousePosition();
        this->updateGui();
    }if(this->scoreMenu){
        updateExitButtonScoreTable();
    }
}

void game::render() {
    this->window->clear();
    //Put object here
    this->renderShortCuts(*window);
    this->RenderWords(*this->window);
    if(this->endGame&&!this->scoreMenu) {
        renderGui(this->window);
    }if(!this->endGame) {
        this->renderScore(*this->window);
        this->renderInput(*this->window);
    }if(this->scoreMenu) {
        this->renderScoreTable(*window);
    }
    //last element
    this->window->display();
}


