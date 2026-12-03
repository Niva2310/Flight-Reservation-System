#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <map>
#include <algorithm>

class Chatbot {
public:
    void start() {
        std::cout << "Chatbot: Hi! What is your name?" << std::endl;
        std::string user_input;
        std::getline(std::cin, user_input);
        rememberUserInput("name", user_input);

        std::cout << "Chatbot: Nice to meet you, " << user_input << "!" << std::endl;

        while (true) {
            std::cout << "You: ";
            std::getline(std::cin, user_input);
            if (user_input == "bye" || user_input == "goodbye") {
                std::cout << "Chatbot: Goodbye! Have a nice day!" << std::endl;
                break;
            }
            rememberConversation(user_input);
            std::string response = respond(user_input);
            std::cout << "Chatbot: " << response << std::endl;
        }
    }

private:
    std::vector<std::string> conversation_history;
    std::map<std::string, std::string> user_inputs;

    void rememberUserInput(const std::string& key, const std::string& value) {
        user_inputs[key] = value;
    }

    void rememberConversation(const std::string& input) {
        conversation_history.push_back(input);
    }

    std::string respond(const std::string& input) {
        std::string lower_input = toLowercase(input);

        if (lower_input == "what is my name?" || lower_input == "tell me my name") {
            return "Your name is " + getUserInput("name") + ".";
        } else if (lower_input.find("favorite color") != std::string::npos) {
            return "Your favorite color is " + getUserInput("favorite color") + ".";
        } else if (lower_input.find("tell me") != std::string::npos) {
            std::string key = lower_input.substr(8); // Get the part after "tell me "
            return respondToInquiry(key);
        } else if (lower_input.find("hello") != std::string::npos) {
            return "Hello! How can I assist you today?";
        } else if (lower_input.find("math") != std::string::npos) {
            return handleMath(lower_input);
        } else if (lower_input.find("history") != std::string::npos) {
            return showHistory();
        } else {
            return "I'm not sure what you mean. Could you rephrase that?";
        }
    }

    std::string respondToInquiry(const std::string& key) {
        auto it = user_inputs.find(key);
        if (it != user_inputs.end()) {
            return "Your " + key + " is " + it->second + ".";
        } else {
            return "I don't know your " + key + ". Would you like to tell me?";
        }
    }

    std::string getUserInput(const std::string& key) {
        auto it = user_inputs.find(key);
        if (it != user_inputs.end()) {
            return it->second;
        }
        return "unknown";
    }

    std::string handleMath(const std::string& input) {
        std::string expression = input.substr(input.find("math") + 5); // Get the expression after "math"
        double result = evaluateExpression(expression);
        return "The result is: " + std::to_string(result);
    }

    double evaluateExpression(const std::string& expression) {
        std::istringstream iss(expression);
        double total = 0;
        double number;
        char operation = '+';

        while (iss >> number) {
            if (operation == '+') {
                total += number;
            } else if (operation == '-') {
                total -= number;
            } else if (operation == '*') {
                total *= number;
            } else if (operation == '/') {
                total /= number;
            }
            iss >> operation; // Read the next operator
        }
        return total;
    }

    std::string showHistory() {
        if (conversation_history.empty()) {
            return "I don't remember any previous conversations.";
        }
        std::string history = "Here is your conversation history:\n";
        for (const auto& conv : conversation_history) {
            history += conv + "\n";
        }
        return history;
    }

    std::string toLowercase(const std::string& input) {
        std::string lower_input = input;
        std::transform(lower_input.begin(), lower_input.end(), lower_input.begin(), ::tolower);
        return lower_input;
    }
};

int main() {
    Chatbot chatbot;
    chatbot.start();
    return 0;
}