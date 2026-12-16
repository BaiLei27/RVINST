#include <algorithm>
#include <array>
#include <cctype>
#include <span>

#include "Core/BType.hh"
#include "Core/CType.hh"
#include "Core/IType.hh"
#include "Core/JType.hh"
#include "Core/RType.hh"
#include "Core/R4Type.hh"
#include "Core/SType.hh"
#include "Core/UType.hh"
#include "Util/InstCatalog.hh"

namespace util {
namespace {

    [[nodiscard]] constexpr bool NEEDS_NORM(char c) noexcept
    {
        return '-' == c || '_' == c || ' ' == c || ('A' <= c && c <= 'Z');
    }

    // Stack-normalize separators/case; empty optional if token cannot be a format name.
    [[nodiscard]] std::optional<std::string_view> NormalizeFormatToken(std::string_view s,
                                                                       std::span<char> buf)
    {
        size_t n {};
        for(const unsigned char UC: s) {
            const char C= static_cast<char>(UC);
            if('-' == C || '_' == C || ' ' == C) continue;
            if(n >= buf.size()) return std::nullopt;
            buf[n++]= static_cast<char>(std::tolower(UC));
        }
        return std::string_view(buf.data(), n);
    }

} // namespace

std::vector<InstCatalog> GetAllInstructions(std::optional<InstFormat> filter)
{
    std::vector<InstCatalog> out;
    out.reserve(RType::G_INST_TABLE.size() + R4Type::G_INST_TABLE.size() + IType::G_INST_TABLE.size()
                + SType::G_INST_TABLE.size() + BType::G_INST_TABLE.size() + UType::G_INST_TABLE.size()
                + JType::G_INST_TABLE.size() + CType::G_INST_TABLE.size());

    auto addTable= [&](const auto &table, InstFormat fmt) {
        for(const auto &e: table) {
            if(e.name_.empty()) continue;
            if(0 == e.opcode_ && InstFormat::C != fmt) continue;
            out.emplace_back(e.name_, e.XLEN_, e.keyID_, e.opcode_, fmt);
        }
    };

    if(!filter || InstFormat::R == *filter) addTable(RType::G_INST_TABLE, InstFormat::R);
    if(!filter || InstFormat::R4 == *filter) addTable(R4Type::G_INST_TABLE, InstFormat::R4);
    if(!filter || InstFormat::I == *filter) addTable(IType::G_INST_TABLE, InstFormat::I);
    if(!filter || InstFormat::S == *filter) addTable(SType::G_INST_TABLE, InstFormat::S);
    if(!filter || InstFormat::B == *filter) addTable(BType::G_INST_TABLE, InstFormat::B);
    if(!filter || InstFormat::U == *filter) addTable(UType::G_INST_TABLE, InstFormat::U);
    if(!filter || InstFormat::J == *filter) addTable(JType::G_INST_TABLE, InstFormat::J);
    if(!filter || InstFormat::C == *filter) addTable(CType::G_INST_TABLE, InstFormat::C);

    return out;
}

std::optional<InstFormat> StringToFormat(std::string_view s)
{
    if(s.empty()) return std::nullopt;

    std::array<char, 16> buf {};
    std::string_view key= s;
    if(std::ranges::any_of(s, NEEDS_NORM)) {
        const auto NORM= NormalizeFormatToken(s, buf);
        if(!NORM) return std::nullopt;
        key= *NORM;
    }

    // Exact match; R4 aliases listed first for readability (order does not affect correctness).
    static constexpr std::pair<std::string_view, InstFormat> S_TABLE[]= {
        { "r4",     InstFormat::R4 },
        { "r4type", InstFormat::R4 },
        { "r4t",    InstFormat::R4 },
        { "r",      InstFormat::R  },
        { "rtype",  InstFormat::R  },
        { "rt",     InstFormat::R  },
        { "i",      InstFormat::I  },
        { "itype",  InstFormat::I  },
        { "it",     InstFormat::I  },
        { "s",      InstFormat::S  },
        { "stype",  InstFormat::S  },
        { "st",     InstFormat::S  },
        { "b",      InstFormat::B  },
        { "btype",  InstFormat::B  },
        { "bt",     InstFormat::B  },
        { "u",      InstFormat::U  },
        { "utype",  InstFormat::U  },
        { "ut",     InstFormat::U  },
        { "j",      InstFormat::J  },
        { "jtype",  InstFormat::J  },
        { "jt",     InstFormat::J  },
        { "c",      InstFormat::C  },
        { "ctype",  InstFormat::C  },
        { "ct",     InstFormat::C  },
    };

    for(const auto &[K, FMT]: S_TABLE) {
        if(key == K) return FMT;
    }
    return std::nullopt;
}

} // namespace util
