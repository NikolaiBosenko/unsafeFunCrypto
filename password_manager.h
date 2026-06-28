#pragma once

void addParralelOne(std::string& sym);

void addParralelZerro(std::string& sym);

char translateFromBinToChar(const std::string& sym);

std::string GenerateKey();

void HashPassword(std::string& password, const std::string& key);

void UnHashPassword(std::string& password, const std::string& key);