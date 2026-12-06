
#include "equipment/Equipment.h"

#include <stdexcept>

Equipment::Equipment(
    const std::string &name,
    const std::string &manufacturer,
    const std::string &model,
    const std::string &serialNumber,
    std::int64_t priceCents,
    const std::string &condition)
    : id_(0),
      name_(name),
      manufacturer_(manufacturer),
      model_(model),
      serialNumber_(serialNumber),
      priceCents_(priceCents),
      condition_(condition)
{
    if (name_.empty())
    {
        throw std::invalid_argument("Equipment name cannot be empty");
    }

    if (serialNumber_.empty())
    {
        throw std::invalid_argument("Serial number cannot be empty");
    }

    if (priceCents_ < 0)
    {
        throw std::invalid_argument("Equipment price cannot be negative");
    }
}

std::uint64_t Equipment::getId() const
{
    return id_;
}

const std::string &Equipment::getName() const
{
    return name_;
}

const std::string &Equipment::getManufacturer() const
{
    return manufacturer_;
}

const std::string &Equipment::getModel() const
{
    return model_;
}

const std::string &Equipment::getSerialNumber() const
{
    return serialNumber_;
}

std::int64_t Equipment::getPriceCents() const
{
    return priceCents_;
}

const std::string &Equipment::getCondition() const
{
    return condition_;
}

void Equipment::setName(const std::string &name)
{
    if (name.empty())
    {
        throw std::invalid_argument("Equipment name cannot be empty");
    }
    name_ = name;
}

void Equipment::setManufacturer(const std::string &manufacturer)
{
    manufacturer_ = manufacturer;
}

void Equipment::setModel(const std::string &model)
{
    model_ = model;
}

void Equipment::setSerialNumber(const std::string &serialNumber)
{
    if (serialNumber.empty())
    {
        throw std::invalid_argument("Serial number cannot be empty");
    }
    serialNumber_ = serialNumber;
}

void Equipment::setPriceCents(std::int64_t priceCents)
{
    if (priceCents < 0)
    {
        throw std::invalid_argument("Equipment price cannot be negative");
    }
    priceCents_ = priceCents;
}

void Equipment::setCondition(const std::string &condition)
{
    condition_ = condition;
}
