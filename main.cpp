#include <exception>
#include <ios>
#include <iostream>
#include "include/three.h"


int main(){

	Three a;
	a.print();


	Three b(5, 2);
	b.print();

	Three c{1, 0, 2, 1};
	c.print();


	Three d("21012");
	d.print();

	Three e(c);
	e.print();


	Three f(std::move(d));
	f.print();



	//operations

	Three sum = b.add(c);
	sum.print();

	Three diff = sum.subtract(c);
	diff.print();

	Three copySum = sum.copy();
	copySum.print();

	std::cout<<std::endl;
	std::cout << "b = ";
	b.print();
	std::cout <<"c = ";
	c.print();
	std::cout<<std::endl;

	std::cout << "b > c: " << std::boolalpha << b.greaterThan(c) << std::endl;
	std::cout << "b < c: " << std::boolalpha << b.lessThan(c) << std::endl;
	std::cout << "b == c: " << std::boolalpha << b.equal(c) << std::endl;


	//exception throws
	try {
		Three smaller("10");
		Three bigger("1111");
		Three res = smaller.subtract(bigger);
		res.print();
	} catch (const std::exception &ex){
		std::cerr << "exception " << ex.what() << std::endl;
	}

	return 0;





}