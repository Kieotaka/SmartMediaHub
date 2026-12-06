
#pragma once

#include <odb/core.hxx>

#include <cstdint>
#include <string>

#pragma db object
class Equipment {
public:
    Equipment() = default;

    Equipment(
        const std::string& name,
        const std::string& manufacturer,
        const std::string& model,
        const std::string& serialNumber,
        std::int64_t priceCents,
        const std::string& condition
    );

    std::uint64_t getId() const;
    const std::string& getName() const;
    const std::string& getManufacturer() const;
    const std::string& getModel() const;
    const std::string& getSerialNumber() const;
    std::int64_t getPriceCents() const;
    const std::string& getCondition() const;

    void setName(const std::string& name);
    void setManufacturer(const std::string& manufacturer);
    void setModel(const std::string& model);
    void setSerialNumber(const std::string& serialNumber);
    void setPriceCents(std::int64_t priceCents);
    void setCondition(const std::string& condition);

private:
    friend class odb::access;

    #pragma db id auto
    std::uint64_t id_;

    std::string name_;
    std::string manufacturer_;
    std::string model_;
    std::string serialNumber_;
    std::int64_t priceCents_;
    std::string condition_;
};
