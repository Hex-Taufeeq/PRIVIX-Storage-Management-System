#ifndef CONSOLE_UI_H
#define CONSOLE_UI_H

#include <string>

class ConsoleUI {
public:
    // Windows console mein colors enable karne ke liye
    static void initConsole();

    // Screen clear aur pause
    static void clearScreen();
    static void pauseScreen();

    // Hacker-style colored print functions
    static void printGreen(const std::string& text, bool newLine = true);
    static void printCyan(const std::string& text, bool newLine = true);
    static void printYellow(const std::string& text, bool newLine = true);
    static void printRed(const std::string& text, bool newLine = true);
    static void printBoldWhite(const std::string& text, bool newLine = true);

    // Cyber UI components
    static void printLogoBanner();
    static void printSectionHeader(const std::string& title);
    static void showLoadingBar(const std::string& taskName);
};

#endif
