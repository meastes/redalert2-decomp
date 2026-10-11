// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include "assets/Bytes.hpp"
#include <map>
#include <optional>

namespace ra2 {
std::uint32_t mixHash(std::string name);
class Mix {
    Data data_;
    std::size_t body_ = 0;
    std::map<std::uint32_t,std::pair<std::uint32_t,std::uint32_t>> entries_;
public:
    explicit Mix(Data data);
    std::optional<Data> find(const std::string& name) const;
    std::size_t count() const { return entries_.size(); }
};
class AssetStore {
    std::vector<Mix> archives_;
    std::filesystem::path root_;
    std::map<std::string,std::filesystem::path> files_;
public:
    explicit AssetStore(const std::filesystem::path& root);
    std::optional<Data> find(const std::string& name) const;
    Data require(const std::string& name) const;
};
}
