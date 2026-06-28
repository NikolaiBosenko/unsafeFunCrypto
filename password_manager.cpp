#include <algorithm>
#include <fstream>
#include <vector>
#include <thread>
#include <chrono>
#include <random>
#include <mutex>
#include <cmath>
#include <map>
#include "password_manager.h"



void addParralelOne(std::string& sym) {
	sym += '1';
}

void addParralelZerro(std::string& sym) {
	sym += '0';
}

char translateFromBinToChar(const std::string& sym) {
	char charSym = 0;
	for (int i = 0; i < 8; ++i) {
		char bit = int(sym[i])-48;
		charSym += bit * pow(2, 8 - i);
	}
	return charSym;
}

std::string GenerateKey() {
	std::mt19937 rng(std::random_device{}()); 
	std::uniform_int_distribution<int> dist(0, 10);

	std::string key = "";
	
	size_t len = 128;
	std::string sym;
	std::mutex mtx;
	for (size_t i = 0; i < len; ++i) {
		sym = "";
		for (size_t bites = 0; bites < 8; ++bites) {

			auto addOne = [&]() {
				std::this_thread::sleep_for(std::chrono::microseconds(dist(rng)));
				std::lock_guard<std::mutex> lock(mtx);
				addParralelOne(sym);
				};

			auto addZero = [&]() {
				std::this_thread::sleep_for(std::chrono::microseconds(dist(rng)));
				std::lock_guard<std::mutex> lock(mtx);
				addParralelZerro(sym);
				};

			std::thread th1(addOne);
			std::thread th2(addZero);
			th1.join();
			th2.join();
		}
		std::string tmp_sym = "";
		for (int k = 0; k < 8; ++k) {
			tmp_sym += sym[k];
		}
		char keySym = translateFromBinToChar(tmp_sym);
		key.push_back(keySym);
	}

	auto cond = [](char& c) {
		if (c == '\n')
			c = ' ';
	};

	std::for_each(key.begin(), key.end(), cond);

	return key;
}

void HashPassword(std::string& password, const std::string& key) {
	if (password.size() < 128) {
		int additionalSym = 128 - password.size() + 1;
		for (int i = 0; i < additionalSym; ++i) {
			password += ' ';
		}
	}
	for (size_t i = 0; i < 128; ++i) {
		password[i] ^= key[i];
	}

	auto cond = [](char& c) {
		if (c == '\n') {
			c = ' ';
		}
	};

	std::for_each(password.begin(), password.end(), cond);
}

void UnHashPassword(std::string& password, const std::string& key) {
	
	auto cond = [](char& c) {
		if (c == ' ') {
			c = '\n';
		}
	};

	std::for_each(password.begin(), password.end(), cond);

	for (size_t i = 0; i < 128; ++i) {
		password[i] ^= key[i];
	}
	
}

////struct PasswordManager {
//	PasswordManager();
//
//	/*void SavePasswordToFileHashed(const std::string& passwordHashed, const std::string& user, const std::string& filename) {
//		std::ofstream file(filename);
//		if (file.is_open() and !file.fail()) {
//			file << "password: " << passwordHashed << " user: " << user << " \n";
//		}
//	}*/
//};