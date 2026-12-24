#ifndef INPUT_HPP
#define INPUT_HPP

#include <string>

std::string readLine(const std::string& prompt);
int getValidInt(const std::string& prompt, int minValue, int maxValue);
std::string getValidName(const std::string& prompt);
std::string getValidDate(const std::string& prompt);

#endif
