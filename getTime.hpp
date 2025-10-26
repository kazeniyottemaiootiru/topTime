#ifndef _GETTIME_HPP_
#define _GETTIME_HPP_

#include "function.hpp"

class GetTime {
private:
	SYSTEMTIME systemTime;
public:
	std::string getHour() {
		GetLocalTime(&systemTime);
		std::string temp = std::to_string(systemTime.wHour);

		if (temp.size() < 2) {
			temp = "0" + temp;
		}

		return temp;
	}

	std::string getMinute() {
		GetLocalTime(&systemTime);
		std::string temp = std::to_string(systemTime.wMinute);

		if (temp.size() < 2) {
			temp = "0" + temp;
		}

		return temp;
	}

	std::string getSecond() {
		GetLocalTime(&systemTime);
		std::string temp = std::to_string(systemTime.wSecond);

		if (temp.size() < 2) {
			temp = "0" + temp;
		}

		return temp;
	}

	std::string time() {
		std::stringstream ss;
		ss << getHour() << ":" << getMinute() << ":" << getSecond();
		return ss.str();
	}
};

#endif // !_GETTIME_HPP_
