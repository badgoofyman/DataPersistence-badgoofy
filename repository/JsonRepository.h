#pragma once
#include <fstream>
#include <filesystem>
#include <algorithm>
#include <stdexcept>
#include <nlohmann/json.hpp>
#include "IRepository.h"
#include "Serializers.h"

template<typename T>
class JsonRepository : public IRepository<T> {
public:
    explicit JsonRepository(std::string filePath)
        : filePath_(std::move(filePath)) {}

    std::vector<T> findAll() const override {
        return loadAll();
    }

    std::optional<T> findById(const std::string& id) const override {
        auto items = loadAll();
        auto it = std::find_if(items.begin(), items.end(),
            [&id](const T& item) { return item.id == id; });
        if (it == items.end()) return std::nullopt;
        return *it;
    }

    void save(const T& item) override {
        auto items = loadAll();
        auto it = std::find_if(items.begin(), items.end(),
            [&item](const T& existing) { return existing.id == item.id; });
        if (it != items.end())
            throw std::runtime_error("Item with id '" + item.id + "' already exists");
        items.push_back(item);
        saveAll(items);
    }

    void update(const T& item) override {
        auto items = loadAll();
        auto it = std::find_if(items.begin(), items.end(),
            [&item](const T& existing) { return existing.id == item.id; });
        if (it == items.end())
            throw std::runtime_error("Item with id '" + item.id + "' not found");
        *it = item;
        saveAll(items);
    }

    void remove(const std::string& id) override {
        auto items = loadAll();
        auto it = std::remove_if(items.begin(), items.end(),
            [&id](const T& item) { return item.id == id; });
        if (it == items.end())
            throw std::runtime_error("Item with id '" + id + "' not found");
        items.erase(it, items.end());
        saveAll(items);
    }

private:
    std::string filePath_;

    std::vector<T> loadAll() const {
        std::ifstream f(filePath_);
        if (!f.is_open()) return {};
        try {
            nlohmann::json j = nlohmann::json::parse(f);
            return j.get<std::vector<T>>();
        } catch (const nlohmann::json::parse_error&) {
            return {};
        }
    }

    void saveAll(const std::vector<T>& items) {
        std::filesystem::path p(filePath_);
        if (p.has_parent_path())
            std::filesystem::create_directories(p.parent_path());

        std::ofstream f(filePath_);
        if (!f.is_open())
            throw std::runtime_error("Cannot open file for writing: " + filePath_);

        nlohmann::json j = items;
        f << j.dump(4);
    }
};
