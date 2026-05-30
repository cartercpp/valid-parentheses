#pragma once

#include <utility>
#include <type_traits>
#include <concepts>
#include <cstddef>

template <char... Chars>
struct char_stack;

template <char First, char... Others>
struct char_stack<First, Others...>
{
	static constexpr char top = First;

	using pop = char_stack<Others...>;

	template <char C>
	using push = char_stack<C, First, Others...>;

	static constexpr std::size_t size = 1 + sizeof...(Others);
};

template <>
struct char_stack<>
{
	template <char C>
	using push = char_stack<C>;
	
	static constexpr std::size_t size = 0;
};

template <bool Cond, typename T, typename F>
struct lazy_conditional
{
	using type = typename T::type;
};

template <typename T, typename F>
struct lazy_conditional<false, T, F>
{
	using type = typename F::type;
};

template <typename Stack, char... Chars>
struct valid_parentheses_impl;

template <typename Stack, char First, char... Chars>
struct valid_parentheses_impl<Stack, First, Chars...>
{
	static constexpr bool value = valid_parentheses_impl<Stack, Chars...>::value;
};

template <typename Stack, char... Chars>
struct valid_parentheses_impl<Stack, '(', Chars...>
{
	using NewStack = Stack::template push<'('>;

	static constexpr bool value = valid_parentheses_impl<NewStack, Chars...>::value;
};

struct False
{
	static constexpr bool value = false;
};

template <typename Stack, char... Chars>
struct valid_parentheses_impl<Stack, ')', Chars...>
{
	using NewStack = std::conditional_t<
		(Stack::top == '('),
		typename Stack::pop,
		void
	>;

	static constexpr bool value = lazy_conditional<
		!std::same_as<NewStack, void>,
		std::type_identity<valid_parentheses_impl<NewStack, Chars...>>,
		std::type_identity<False>
	>::type::value;
};

template <typename Stack>
struct valid_parentheses_impl<Stack>
{
	static constexpr bool value = (Stack::size == 0);
};

template <char... Chars>
constexpr bool valid_parentheses_v = valid_parentheses_impl<char_stack<>, Chars...>::value;