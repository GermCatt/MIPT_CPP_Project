#ifndef MIPT_CPP_PROJECT1_CONTAINER_HPP
#define MIPT_CPP_PROJECT1_CONTAINER_HPP

#include <unordered_map>
#include <functional>
#include <memory>
#include <string>
#include <typeindex>
#include <vector>

class Container final {
private:
  template<typename T>
  using Factory =
      std::function<std::unique_ptr<T>(Container&)>;

  template<typename T>
  using FactoryMap =
      std::unordered_map<std::string, Factory<T>>;

  class IFactoryStorage {
  public:
    virtual ~IFactoryStorage() = default;
  };

  template<typename T>
  class FactoryStorage final : public IFactoryStorage {
  public:
    FactoryMap<T> factories_;
  };

  std::unordered_map<std::type_index, std::unique_ptr<IFactoryStorage> > factories_;

  template<typename T>
  FactoryStorage<T>& GetStorage();

public:
  template<typename T, typename Implementation = T, typename... Dependencies>
  void Register(const std::string& name = "default");

  template<typename T>
  void RegisterFactory(const std::string& name,Factory<T> factory);

  template<typename T>
  std::unique_ptr<T> Create(const std::string& name = "default"
  );

  template<typename T>
  std::vector<std::string> GetNames() const;
};

#include "Container.tpp"
#endif