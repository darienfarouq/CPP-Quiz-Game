#include <iostream>  
#include <chrono> 
#include <thread> 
#include <atomic> 
#include <vector> 
#include <cctype> 
using namespace std::chrono;
using namespace std::this_thread;
using namespace std;

atomic<bool> answered(false); 
char ans;
int pnts = 0;

struct Question {
    string q; 
    string a, b, c; 
    char correct; 
};

void getAnswer(char& ans) { 
    cin >> ans;
    answered = true;
}

bool timer(int sec, char correctAnswer) {
    answered = false;
    ans = ' ';

    thread inputThread(getAnswer, ref(ans));

    for (int t = sec; t >= 0; t--) {
        if (answered==true) break;
        cout << "\rTime left: " << t << " seconds." << flush;
        sleep_for(seconds(1));
    }
    cout << "\n";

    if (!answered) {
        cout << "Time's up!\n";
        if (inputThread.joinable()) {
            inputThread.detach();  
        }
    }
    else {
        if (inputThread.joinable()) {
            inputThread.join();
        }
    }

    if (answered && (tolower(ans) == tolower(correctAnswer))) {
        cout << "Correct!\n";
        pnts++;
        return true;
    }
    else if (answered) {
        cout << "Wrong! Correct answer was [" << (char)toupper(correctAnswer) << "]\n"; 
        return false;
    }
    else {
        cout << "No answer provided. Correct answer was [" << (char)toupper(correctAnswer) << "]\n";
        return false;
    }
}

vector<Question> easyQs = {
    {"What is the color of a ripe banana?", "Blue", "Yellow", "Red", 'b'},
    {"What animal says \"meow\"?", "Cat", "Dog", "Bird", 'a'},
    {"How many wheels does a bicycle have?", "Four", "One", "Two", 'c'},
    {"What do you call a baby cat?", "Puupy", "Kitten", "Lama", 'b'},
    {"What drink that comes from cows?", "Water", "Milk", "Tea", 'b'},
    {"What shape is a basketball?", "Sphere", "Circle", "Oval", 'a'},
    {"What do you use to cut paper?", "Sniper", "Knife", "Scissors", 'c'},
    {"What do you call water when it turns solid?", "Solid water", "Ice", "Vapour", 'b'},
    {"What fruit is red and often used in pies?", "Apples", "Strawberries", "Pomegranates", 'a'},
    {"What do birds use to fly?", "Planes", "Rockets", "Wings", 'c'},
    {"What day comes after Friday?", "Monday", "Saturday", "Wednesday", 'b'},
    {"What is the main ingredient in bread?", "Rice", "Flour", "Sugar", 'b'},
    {"What is the capital of France?", "Paris", "London", "Rome", 'a'},
    {"What color do you get when you mix red and white?", "Pink", "Purple", "Orange", 'a'},
    {"Which is the tallest animal?", "Elephant", "Giraffe", "Lion", 'b'},
    {"Which fruit is yellow and sour?", "Banana", "Lemon", "Apple", 'b'},
    {"Which season is the coldest?", "Winter", "Summer", "Spring", 'a'},
    {"What do bees produce?", "Honey", "Milk", "Water", 'a'},
    {"Which animal is known as man's best friend?", "Cat", "Dog", "Bird", 'b'},
    {"How many legs does a spider have?", "Six", "Eight", "Ten", 'b'},
    {"What is 2 + 2?", "3", "4", "5", 'b'},
    {"How many days are there in a week?", "5", "6", "7", 'c'},
    {"What do you wear on your feet?", "Gloves", "Shoes", "Hats", 'b'},
    {"What do you drink when thirsty?", "Water", "Juice", "Oil", 'a'},
    {"Which planet do we live on?", "Mars", "Earth", "Venus", 'b'},
    {"What do you use to write?", "Pen", "Brush", "Fork", 'a'},
    {"What color is the sky on a clear day?", "Green", "Blue", "Yellow", 'b'},
    {"What is the opposite of hot?", "Cold", "Warm", "Cool", 'a'},
    {"What animal barks?", "Cat", "Dog", "Cow", 'b'},
    {"Which fruit is red and has seeds on the outside?", "Strawberry", "Apple", "Grape", 'a'}
};

vector<Question> mediumQs = {
    {"Which planet is known as the Red Planet?", "Earth", "Mars", "Jupiter", 'b'},
    {"What gas do plants absorb from the atmosphere?", "Oxygen", "Carbon Dioxide", "Nitrogen", 'b'},
    {"Who wrote 'Romeo and Juliet'?", "Charles Dickens", "William Shakespeare", "Mark Twain", 'b'},
    {"What is the boiling point of water?", "90°C", "100°C", "110°C", 'b'},
    {"Which ocean is the largest?", "Atlantic", "Indian", "Pacific", 'c'},
    {"What is the hardest natural substance?", "Gold", "Diamond", "Silver", 'b'},
    {"What is the main language spoken in Brazil?", "Spanish", "Portuguese", "English", 'b'},
    {"Which country is famous for the Eiffel Tower?", "Italy", "France", "Germany", 'b'},
    {"Who discovered penicillin?", "Marie Curie", "Alexander Fleming", "Louis Pasteur", 'b'},
    {"What is the capital of Japan?", "Tokyo", "Beijing", "Seoul", 'a'},
    {"What is the chemical formula for water?", "H2O", "CO2", "NaCl", 'a'},
    {"How many sides does a hexagon have?", "Five", "Six", "Seven", 'b'},
    {"Which continent is Egypt located in?", "Asia", "Africa", "Europe", 'b'},
    {"What is the currency of the United States?", "Dollar", "Euro", "Yen", 'a'},
    {"What does DNA stand for?", "Deoxyribonucleic Acid", "Dynamic Nuclear Atom", "Double Neon Atom", 'a'},
    {"Which organ filters blood in the human body?", "Heart", "Kidneys", "Liver", 'b'},
    {"What year did the Titanic sink?", "1912", "1905", "1920", 'a'},
    {"What is the largest planet in our solar system?", "Saturn", "Jupiter", "Neptune", 'b'},
    {"Who painted the Mona Lisa?", "Vincent Van Gogh", "Leonardo da Vinci", "Pablo Picasso", 'b'},
    {"Which vitamin is known as the sunshine vitamin?", "Vitamin A", "Vitamin D", "Vitamin C", 'b'},
    {"What is the capital city of Canada?", "Toronto", "Ottawa", "Vancouver", 'b'},
    {"Which element has the chemical symbol 'O'?", "Gold", "Oxygen", "Osmium", 'b'},
    {"How many players are there in a football (soccer) team on the field?", "10", "11", "12", 'b'},
    {"What is the process by which plants make food?", "Photosynthesis", "Respiration", "Fermentation", 'a'},
    {"What is the largest mammal?", "Elephant", "Blue Whale", "Giraffe", 'b'},
    {"Who was the first person to step on the moon?", "Buzz Aldrin", "Neil Armstrong", "Yuri Gagarin", 'b'},
    {"Which country is known as the Land of the Rising Sun?", "China", "Japan", "South Korea", 'b'},
    {"What gas do humans breathe in?", "Oxygen", "Carbon Dioxide", "Nitrogen", 'a'},
    {"What is the freezing point of water?", "0°C", "32°C", "100°C", 'a'}
};

vector<Question> hardQs = {
    {"What is the smallest prime number greater than 100?", "101", "103", "107", 'a'},
    {"Who developed the theory of general relativity?", "Isaac Newton", "Albert Einstein", "Niels Bohr", 'b'},
    {"What is the longest river in the world?", "Amazon", "Nile", "Yangtze", 'b'},
    {"Which planet has the most moons?", "Jupiter", "Saturn", "Uranus", 'a'},
    {"In which year was the United Nations founded?", "1945", "1939", "1919", 'a'},
    {"What is the chemical symbol for the element with atomic number 79?", "Au", "Ag", "Pb", 'a'},
    {"Who wrote the novel '1984'?", "George Orwell", "Aldous Huxley", "Ray Bradbury", 'a'},
    {"Which organ in the human body produces insulin?", "Liver", "Pancreas", "Kidney", 'b'},
    {"What is the capital of Mongolia?", "Ulaanbaatar", "Astana", "Bishkek", 'a'},
    {"What language has the most native speakers worldwide?", "English", "Mandarin Chinese", "Spanish", 'b'},
    {"What is the term for animals that eat both plants and meat?", "Carnivores", "Herbivores", "Omnivores", 'c'},
    {"Who painted 'The Starry Night'?", "Vincent van Gogh", "Pablo Picasso", "Claude Monet", 'a'},
    {"Which gas is most abundant in Earth's atmosphere?", "Oxygen", "Nitrogen", "Carbon Dioxide", 'b'},
    {"What is the square root of 256?", "14", "16", "18", 'b'},
    {"In computing, what does 'CPU' stand for?", "Central Processing Unit", "Computer Personal Unit", "Control Processing Unit", 'a'},
    {"What year did World War II end?", "1945", "1944", "1946", 'a'},
    {"Which metal has the highest electrical conductivity?", "Gold", "Copper", "Silver", 'c'},
    {"What is the capital city of Finland?", "Stockholm", "Oslo", "Helsinki", 'c'},
    {"In physics, what is the unit of electrical resistance?", "Ohm", "Tesla", "Volt", 'a'},
    {"What is the rarest blood type?", "O-", "AB-", "AB+", 'b'},
    {"Who is the founder of modern nursing?", "Florence Nightingale", "Marie Curie", "Clara Barton", 'a'},
    {"What is the chemical formula for table salt?", "NaCl", "KCl", "CaCl2", 'a'},
    {"Which scientist is known as the father of modern chemistry?", "Antoine Lavoisier", "Dmitri Mendeleev", "Robert Boyle", 'a'},
    {"What is the hardest known natural material?", "Diamond", "Corundum", "Topaz", 'a'},
    {"Who composed the Four Seasons?", "Antonio Vivaldi", "Johann Sebastian Bach", "Ludwig van Beethoven", 'a'},
    {"What is the largest internal organ in the human body?", "Liver", "Heart", "Lungs", 'a'},
    {"Which country gifted the Statue of Liberty to the USA?", "England", "France", "Germany", 'b'},
    {"What year was the Declaration of Independence signed?", "1776", "1783", "1812", 'a'},
    {"Which particle has a negative charge?", "Proton", "Electron", "Neutron", 'b'}
};

int main() {
    int timeChoice, diffChoice, numQuestions;

    cout << "Welcome to the Quiz Game!\n";

    cout << "Choose the time for each question:\n";
    cout << "[1] 10 seconds\n[2] 20 seconds\n[3] 30 seconds\n";
    cin >> timeChoice;

    int timePerQ = (timeChoice == 1) ? 10 : (timeChoice == 2) ? 20 : 30;

    cout << "\nChoose difficulty level:\n";
    cout << "[1] Easy\n[2] Medium\n[3] Hard\n";
    cin >> diffChoice;

    cout << "\nChoose number of questions:\n";
    cout << "[1] 10 questions\n[2] 20 questions\n[3] 30 questions\n";
    cin >> numQuestions;

    int totalQs = (numQuestions == 1) ? 10 : (numQuestions == 2) ? 20 : 30;

    vector<Question>* chosenQs;

    if (diffChoice == 1) chosenQs = &easyQs;
    else if (diffChoice == 2) chosenQs = &mediumQs;
    else chosenQs = &hardQs;

    if ((int)(*chosenQs).size() < totalQs) { 
        cout << "Not enough questions in the chosen difficulty.\n";
        return 1;
    }

    pnts = 0;
    for (int i = 0; i < totalQs; i++) {
        cout << "\nQ" << (i + 1) << ": " << (*chosenQs)[i].q << "\n";
        cout << "[a] " << (*chosenQs)[i].a << "\n";
        cout << "[b] " << (*chosenQs)[i].b << "\n";
        cout << "[c] " << (*chosenQs)[i].c << "\n";
        timer(timePerQ, (*chosenQs)[i].correct);
    }

    cout << "\nGame over! Your score: " << pnts << "/" << totalQs << "\n";

    return 0;
}