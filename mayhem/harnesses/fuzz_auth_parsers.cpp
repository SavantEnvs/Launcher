// Authentication server replies (launcher/minecraft/auth/Parsers.cpp): XBox token, Mojang token, profile
// (skins/capes, base64 texture properties), entitlements and rollout responses. First byte selects one.
#include "fuzz_common.h"
#include "minecraft/auth/Parsers.h"

extern "C" int LLVMFuzzerInitialize(int*, char***) { fuzz::initApp(); return 0; }

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    if (size < 1)
        return -1;
    QByteArray body(reinterpret_cast<const char*>(data + 1), static_cast<qsizetype>(size - 1));
    switch (data[0] % 6) {
        case 0: {
            Token t;
            Parsers::parseXTokenResponse(body, t, "fuzz");
            break;
        }
        case 1: {
            Token t;
            Parsers::parseMojangResponse(body, t);
            break;
        }
        case 2: {
            MinecraftProfile p;
            Parsers::parseMinecraftProfile(body, p);
            break;
        }
        case 3: {
            MinecraftProfile p;
            Parsers::parseMinecraftProfileMojang(body, p);
            break;
        }
        case 4: {
            MinecraftEntitlement e;
            Parsers::parseMinecraftEntitlements(body, e);
            break;
        }
        default: {
            bool r = false;
            Parsers::parseRolloutResponse(body, r);
            break;
        }
    }
    return 0;
}
