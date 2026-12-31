// Copyright 2026 Peter Dimov
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

// https://github.com/boostorg/uuid/issues/208

#define BOOST_UUID_REPORT_IMPLEMENTATION

#include <boost/uuid/uuid.hpp>
#include <boost/uuid/uuid_io.hpp>
#include <boost/core/lightweight_test.hpp>
#include <string>

using namespace boost::uuids;

template<class Ch> void test( Ch const* str, int pos, from_chars_error err )
{
    Ch const* first = str;
    Ch const* last = first + std::char_traits<Ch>::length( first );

    uuid u;

    from_chars_result<Ch> r = from_chars( first, last, u );

    BOOST_TEST_EQ( r.ptr, first + pos );

    BOOST_TEST( r.ec == err );
    BOOST_TEST_EQ( static_cast<int>( r.ec ), static_cast<int>( err ) );
    BOOST_TEST_EQ( static_cast<bool>( r ), ( err == from_chars_error::none ) );
}

int main()
{
    // Narrowing validation bypass for char16_t

    // 0x0130 & 0xFF == '0'
    test(  u"00000000-0000-0000-0000-00000000000\u0130", 35, from_chars_error::hex_digit_expected );

    // 0x1041 & 0xFF == 'A'
    test(  u"00000000-0000-0000-0000-00000000000\u1041", 35, from_chars_error::hex_digit_expected );

    // 0x8066 & 0xFF == 'f'
    test(  u"00000000-0000-0000-0000-00000000000\u8066", 35, from_chars_error::hex_digit_expected );

    // 0x012D & 0xFF == '-'
    test(  u"00000000\u012D0000-0000-0000-000000000000", 8, from_chars_error::dash_expected );

    // Narrowing validation bypass for char32_t

    // 0x0130 & 0xFF == '0'
    test(  U"00000000-0000-0000-0000-00000000000\u0130", 35, from_chars_error::hex_digit_expected );

    // 0x010030 & 0xFF == '0'
    test(  U"00000000-0000-0000-0000-00000000000\U00010030", 35, from_chars_error::hex_digit_expected );

    // 0x1041 & 0xFF == 'A'
    test(  U"00000000-0000-0000-0000-00000000000\u1041", 35, from_chars_error::hex_digit_expected );

    // 0x100041 & 0xFF == 'A'
    test(  U"00000000-0000-0000-0000-00000000000\U00100041", 35, from_chars_error::hex_digit_expected );

    // 0x8066 & 0xFF == 'f'
    test(  U"00000000-0000-0000-0000-00000000000\u8066", 35, from_chars_error::hex_digit_expected );

    // 0x102D & 0xFF == '-'
    test(  U"00000000\u102D0000-0000-0000-000000000000", 8, from_chars_error::dash_expected );

    // 0x10002D & 0xFF == '-'
    test(  U"00000000\U0010002D0000-0000-0000-000000000000", 8, from_chars_error::dash_expected );

    return boost::report_errors();
}
