#include <algorithm>
#include <type_traits>
#include <utility>

#include "common/errors.hpp"

template<typename T>
Container::FactoryStorage<T>& Container::GetStorage() {
  std::type_index key = typeid(FactoryStorage<T>);
  auto it = factories_.find(key);
  if (it == factories_.end()) {
    it = factories_.emplace(key, std::make_unique<FactoryStorage<T>>()).first;
  }
  return static_cast<FactoryStorage<T>&>(*it->second);
}

template<typename T>
void Container::RegisterFactory(const std::string& name, Factory<T> factory) {
  if (!factory) {
    throw ContainerRegistrationError("Factory is empty");
  }
  auto& storage = GetStorage<T>();
  if (storage.factories_.contains(name)) {
    throw ContainerRegistrationError(
        "Factory already registered: " + name
    );
  }
  storage.factories_.emplace(name, std::move(factory));
}

template<typename T, typename Implementation, typename... Dependencies>
void Container::Register(const std::string& name) {
  static_assert(std::is_convertible_v<Implementation*, T*>,"Incompatible implementation type");
  static_assert(std::is_same_v<T, Implementation> ||
                std::has_virtual_destructor_v<T>, "Interface must have a virtual destructor");
  RegisterFactory<T>(name, [](Container& container) {
    return std::make_unique<Implementation>(container.Create<Dependencies>()...);
      }
  );
}

template<typename T>
std::unique_ptr<T> Container::Create(const std::string& name) {
  auto it = factories_.find(typeid(FactoryStorage<T>));
  if (it == factories_.end()) {
    throw ContainerResolutionError(
        std::string("Type not registered: ") +
        typeid(T).name()
    );
  }

  auto& storage = static_cast<FactoryStorage<T>&>(*it->second);
  auto factory = storage.factories_.find(name);
  if (factory == storage.factories_.end()) {
    throw ContainerResolutionError("Factory not registered: " + name);
  }
  auto result = factory->second(*this);
  if (!result) {
    throw ContainerResolutionError("Factory returned nullptr: " + name);
  }
  return result;
}

template<typename T>
std::vector<std::string> Container::GetNames() const {
  auto it = factories_.find(typeid(FactoryStorage<T>));
  if (it == factories_.end()) {
    return {};
  }
  const auto& storage = static_cast<const FactoryStorage<T>&>(*it->second);
  std::vector<std::string> names;
  names.reserve(storage.factories_.size());
  for (const auto& entry : storage.factories_) {
    names.push_back(entry.first);
  }
  std::sort(names.begin(), names.end());
  return names;
}