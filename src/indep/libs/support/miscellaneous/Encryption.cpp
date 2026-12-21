#include <new>
#include <string.h>

// PC 005CBD90..005CBEB6 | PS2 EncryptDecrypt__FPCciPcT0
void EncryptDecrypt(const char* inBuf, int inLen, char* outBuf, const char* smallKey)
{
    const unsigned int primes[12] = {
        857u, 2999u, 3767u, 4583u, 3061u, 641u,
        2099u, 2371u, 3203u, 4721u, 4903u, 3491u
    };
    int smallKeyLen = static_cast<int>(strlen(smallKey));
    int keyLen = smallKeyLen * 4;
    unsigned char* key = new unsigned char[keyLen];
    int p = 0;
    for (int j = 0; j < smallKeyLen; ++j)
    {
        key[j * 4] = static_cast<unsigned char>(primes[p] * smallKey[j]);
        key[j * 4 + 1] = static_cast<unsigned char>(primes[p + 1] * smallKey[j]);
        key[j * 4 + 2] = static_cast<unsigned char>(primes[p + 2] * smallKey[j]);
        key[j * 4 + 3] = static_cast<unsigned char>(primes[p + 3] * smallKey[j]);
        p = (p + 4) % 12;
    }
    for (int j = 0; j < inLen; ++j)
        outBuf[j] = static_cast<char>(key[j % keyLen] ^ inBuf[j]);
    delete[] key;
}
