#pragma once

#include <exception>
#include <string>

/// <summary>
/// Creates custom exceptions
/// </summary>
class MyException :public std::exception {
	
public:
	MyException(const std::string m = "My Custom Exception") : msg(m) {}
	~MyException(void) {}

	const char* what() const noexcept override {
		return msg.c_str();
	}

private:
	std::string msg;

};

