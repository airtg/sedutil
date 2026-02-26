#include <gtest/gtest.h>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>

extern "C" {
#include "pbkdf2.h"
#include "sha1.h"
#include "hmac.h"
}

// Test vectors from RFC 6070

struct PBKDF2TestVector {
    std::string password;
    std::string salt;
    int iterations;
    int dkLen;
    std::string expected_hex;
};

std::string hexStr(const uint8_t *data, int len)
{
    std::stringstream ss;
    ss << std::hex << std::setfill('0');
    for (int i = 0; i < len; ++i) {
        ss << std::setw(2) << static_cast<int>(data[i]);
    }
    return ss.str();
}

class PBKDF2Test : public ::testing::TestWithParam<PBKDF2TestVector> {
};

TEST_P(PBKDF2Test, RFC6070_SHA1) {
    const PBKDF2TestVector& param = GetParam();

    std::vector<uint8_t> out(param.dkLen);

    cf_pbkdf2_hmac(
        reinterpret_cast<const uint8_t*>(param.password.data()), param.password.size(),
        reinterpret_cast<const uint8_t*>(param.salt.data()), param.salt.size(),
        param.iterations,
        out.data(), param.dkLen,
        &cf_sha1
    );

    EXPECT_EQ(hexStr(out.data(), param.dkLen), param.expected_hex);
}

INSTANTIATE_TEST_SUITE_P(
    RFC6070_SHA1_Vectors,
    PBKDF2Test,
    ::testing::Values(
        PBKDF2TestVector{
            "password",
            "salt",
            1,
            20,
            "0c60c80f961f0e71f3a9b524af6012062fe037a6"
        },
        PBKDF2TestVector{
            "password",
            "salt",
            2,
            20,
            "ea6c014dc72d6f8ccd1ed925db7419192c0f745a"
        },
        PBKDF2TestVector{
            "password",
            "salt",
            4096,
            20,
            "4b007901b765489abead49d926f721d065a429c1"
        }
        // Adding more vectors might make the test slow if iterations are high,
        // limiting to these for now as they cover basic functionality.
    )
);
