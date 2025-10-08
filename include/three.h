#ifndef THREE_H
#define THREE_H

#include <cstddef>
#include <initializer_list>
#include <string>


class Three {
public:	
	Three();
	Three(const size_t &n, unsigned char t = 0);
	Three(const std::initializer_list<unsigned char> &t);
	Three(const std::string &t);
	Three(const Three &other);
	Three( Three &&other) noexcept;

	virtual ~Three() noexcept;


	Three add(const Three &other) const;
	Three subtract(const Three &other) const ;
	Three copy() const;

	//ariphmetic
	// Three addAssign(const Three &other) const;
	// Three subtractAssign(const Three &other) const;


	//equals
	bool greaterThan(const Three &other) const;
	bool lessThan(const Three &other) const;
	bool equal(const Three &other) const;


	void print() const;
	size_t getSize() const;


private:
	unsigned char *digits;
	size_t size;

	static void validate(unsigned char digit);
	void clear() noexcept;
	void leadZeroDelete() noexcept;

};


#endif