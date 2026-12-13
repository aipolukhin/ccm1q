enum Sign { Negative = -1, Positive = 3 };
struct Bits { unsigned int unsigned_part : 5; signed int signed_part : 4; };
union Value { unsigned long whole; unsigned char bytes[4]; };
int use(struct Bits *fields, union Value *value, enum Sign sign)
{
    fields->signed_part = sign;
    return fields->unsigned_part + fields->signed_part + value->bytes[2];
}
