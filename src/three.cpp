#include "../include/three.h"
#include <iostream>
#include <algorithm>
#include <ostream>
#include <stdexcept>



//дефолтный
Three::Three() : digits(nullptr), size(0) {
}


//с заполнением
Three::Three(const size_t &size, unsigned char inp) {
	validate(inp);
	this->size = size;
	this->digits = new unsigned char[size];
	for (size_t i = 0; i < size; i++){
		this->digits[i] = inp;
	}
	leadZeroDelete();
}


//из списка инициализации
Three::Three(const std::initializer_list<unsigned char> &inp){
	size = inp.size();
	digits = new unsigned char[size];
	size_t i = 0;
	for (auto digit : inp){
		validate(digit);
		digits[i++] = digit;
	}
	leadZeroDelete();

}


//из строки
Three::Three(const std::string &inp){
	size = inp.size();
	digits = new unsigned char[size];
	for(size_t i = 0; i < size; i++){
		if (inp[size - i - 1] < '0' || inp[size - i - 1] > '2'){
			clear();
			throw std::invalid_argument("string constists not only of 3 base integers");
		}
		digits[i] = inp[size - i - 1] - '0';
	}
	leadZeroDelete();


}


//копирующий 
Three::Three(const Three &other){
	size = other.size;
	digits = new unsigned char[size];
	for(size_t i = 0; i < size; i++){
		digits[i] = other.digits[i];
	}

}


//перемещающий
Three::Three(Three &&other) noexcept{
	size = other.size;
	digits = other.digits;
	other.digits = nullptr;
	other.size = 0;
}


Three::~Three() noexcept{
	clear();
}


Three Three::add(const Three &other) const{
	size_t maxSize = std::max(size, other.size);
	Three result;
	result.size = maxSize + 1;
	result.digits = new unsigned char[result.size]();
	unsigned char ost = 0;
	for (size_t i = 0; i < maxSize; i++){
		unsigned char a = (i < size) ? digits[i]:0;
		unsigned char b = (i < other.size) ? other.digits[i]:0;
		unsigned char sum = a + b + ost;
		result.digits[i] = sum % 3;
		ost = sum / 3;
	}
	if (ost) {
		result.digits[maxSize] = ost;
	}
	result.leadZeroDelete();
	return result;
}


Three Three::subtract(const Three &other) const{
	if (lessThan(other)){
		throw std::domain_error("negative number occures");
	}
	Three result;
	result.size = size;
	result.digits = new unsigned char[result.size]();
	int ost = 0;
	for (size_t i = 0; i < size; i++){
		int a = (i < size) ? digits[i]: 0;
		int b = (i < other.size) ? other.digits[i]:0;
		int diff = a - b - ost;
		if (diff < 0){
			diff += 3;
			ost = 1;
		} else {
			ost = 0;
		}
		result.digits[i] = static_cast<unsigned char>(diff);
	}
	result.leadZeroDelete();
	return result;
}


Three Three::copy() const {
	return Three(*this);
}


bool Three::greaterThan(const Three &other) const {
	if (size != other.size){
		return size > other.size;
	}
	for (size_t i = size; i  > 0; i--){
		if (digits[i - 1] != other.digits[i - 1]){
			return digits[i - 1] > other.digits[i - 1];
		}
	}
	return false;
}


bool Three::lessThan(const Three &other) const {
	if (size != other.size){
		return size < other.size;
	}
	for(size_t i = size; i > 0; i--){
		if (digits[i - 1] != other.digits[i - 1]) {
			return digits[i - 1] < other.digits[i - 1];
		}
	}
	return false;
}


bool Three::equal(const Three &other) const {
	if (size != other.size) {
		return false;
	}
	for (size_t i = 0; i < size; i++){
		if (digits[i] != other.digits[i]){
			return false;
		}
	}
	return true;
}


void Three::print() const {
	if(size == 0 || digits == nullptr){
		std::cout<< "0" << std::endl;
		return;
	}
	for (size_t i = size; i > 0; i--){
		std::cout<<static_cast<int>(digits[i - 1]);
	}
	std::cout<<std::endl;
}


size_t Three::getSize() const {
	return size;
}


void Three::validate(unsigned char digit) {
	if (digit > 2) {
		throw std::invalid_argument("digit from [0, 1, 2]");
	}
}
void Three::clear() noexcept{
	delete[] digits;
	digits = nullptr;
	size = 0;
}


void Three::leadZeroDelete() noexcept {
	if (digits == nullptr){
		return;
	}
	while (size > 0 && digits[size - 1] == 0){
		--size;
	}
	
	
	if (size == 0) {
		clear();
		return;
	} 
	unsigned char *newDigits = new unsigned char[size];
	for(size_t i = 0; i < size; i++){
		newDigits[i] = digits[i];
	}
	delete[] digits;
	digits = newDigits;
}


