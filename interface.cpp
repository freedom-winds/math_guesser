#include "interface.h"
#include <iostream>
#include <string>

Interface::Interface() {
    // Constructor
}

void Interface::run() {
    std::cout << "C++ Math Shell v0.1" << std::endl;
    std::string input;

    while (true) {
        std::cout << ">> ";
        std::getline(std::cin, input);

        if (input == "exit" || input == "quit") {
            break;
        }

        // 1. Tokenize the input
        auto tokens = tokenizer.tokenize(input);

        // 2. Parse and Evaluate (This part requires a full parser, e.g., Shunting-yard. We'll fake it for now)
        // For demonstration, we'll just show the tokens.
        std::cout << "Tokens: ";
        for (const auto& token : tokens) {
            std::cout << token.value << " ";
        }
        std::cout << std::endl;

        // In a real system: MathType result = parser.parse(tokens).evaluate(kernel);
        // Fake evaluation
        MathType result = kernel.evaluate(input);

        // 3. Store and Print Result
        kernel.storeResult(result);
        std::cout << "Ans[0] = ";
        boost::apply_visitor(PrintVisitor(), kernel.getAns(0));
        std::cout << std::endl;
    }
}