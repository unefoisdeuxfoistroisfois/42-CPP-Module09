#ifndef RPN_HPP
#define RPN_HPP

class RPN{
	private :

	public :
		RPN();
		RPN(const RPN &src);
		RPN &operator=(const RPN &rhs);
		~RPN();

		void ftCalculator(const char *expression);
};

#endif