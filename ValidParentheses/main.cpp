#include "valid_parentheses.hpp"

int main()
{
	constexpr bool b = valid_parentheses_v<'(', '1', '+', '2', ')', '*', '(', '1', '+', '2'>;
	constexpr bool b2 = valid_parentheses_v<'(', '1', '+', '2', ')', '*', '(', '1', '+', '2', ')'>;
	static_assert(!b && b2);
}