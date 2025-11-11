#pragma once

// Домашняя наработка: замены в строке

// • Представьте вас просят заменить все вхождения подстроки в строке.
// std::string str = "Hello, $name, how are you doing, $name?";
// std::string from = "$name";
// std::string to = "Eric";
// • Напишите здесь нечто, может быть какую-то функцию?
// std::cout << str << std::endl;
// > Hello, Eric, how are you doing, Eric?
// • Как вы это сделаете?

int replace_all(string& str, const string& from, const string& to);
