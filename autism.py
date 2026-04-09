def decimal_to_base26(num):
    result = ""
    while num > 0:
        num -= 1
        remainder = num % 26
        result += chr(ord('A') + remainder)
        num //= 26
    return ''.join(reversed(result))


def base26_to_decimal(base26_str):
    result = 0
    for char in base26_str:
        result = result * 26 + (ord(char) - ord('A') + 1)
    return result


