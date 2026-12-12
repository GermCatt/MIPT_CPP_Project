//
// Created by Леонид Наумов on 01.12.2026.
//

#ifndef MIPT_CPP_PROJECT1_CONTEINER_HPP
#define MIPT_CPP_PROJECT1_CONTEINER_HPP
#include <unordered_map>
#include <functional>
#include <memory>
#include <string>
#include <typeindex>
#include "common/errors.hpp"
#include <utility>


class Container {
private:
  template<typename T>
  using Fabric = std::function<std::unique_ptr<T>(Container&)>;
  template<typename T>
  using FabricMap = std::unordered_map<std::string, Fabric<T>>;

  class IFabricStorage {
  public:
    virtual ~IFabricStorage() = default;
  };

  template<typename T>
  class FabricStorage : public IFabricStorage {
  public:
    FabricMap<T> fabric;
  };

  std::unordered_map<std::type_index, std::unique_ptr<IFabricStorage>> fabrics_;

  template<typename T>
  FabricStorage<T>& GetStorage() {
    std::type_index key = typeid(T);
    auto iterator = fabrics_.find(key);
    if (iterator == fabrics_.end()) {
      iterator = fabrics_.emplace(key, std::make_unique<FabricStorage<T>>()).first;
    }
    return static_cast<FabricStorage<T>&>(*iterator->second);
  }
public:
  template<typename T>
  void Register(const std::string& name, Fabric<T> fabric) {
    if (!fabric) {
      throw ContainerRegistrationError("фабрика пуста");
    }
    FabricStorage<T>& storage = GetStorage<T>();
    if (storage.fabric.find(name) != storage.fabric.end()) {
      throw ContainerRegistrationError("Фабрика уже зарегистрирована");
    }
    storage.fabric.emplace(name, std::move(fabric));
  }

  template<typename T>
  std::unique_ptr<T> Create(const std::string& name = "default") {
    auto iterator = fabrics_.find(typeid(T));
    if (iterator == fabrics_.end()) {
      throw ContainerResolutionError("Тип не зарегестрирован");
    }
    auto& storage = static_cast<FabricStorage<T>&>(*iterator->second);
    auto fabric = storage.fabric.find(name);
    if (fabric == storage.fabric.end()) {
      throw ContainerResolutionError("Фабрика не зарегистрирована");
    }
    return fabric->second(*this);
  }
  template<typename T, typename... Dependencies>
  void Register(const std::string& name = "default") {
    Register<T>(name, [](Container& c) {
        return std::make_unique<T>(c.Create<Dependencies>()...);
    });
  }
};

#endif // MIPT_CPP_PROJECT1_CONTEINER_HPP
