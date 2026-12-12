
#ifndef MIPT_CPP_PROJECT1_REGISTRATION_HPP
#define MIPT_CPP_PROJECT1_REGISTRATION_HPP
#include "Algorithms/AlgorithmRegistry.hpp"
#include "Containers/Container.hpp"

void RegisterComponents(Container& container);
void RegisterAlgorithms(Container& container,AlgorithmRegistry& registry);
#endif // MIPT_CPP_PROJECT1_REGISTRATION_HPP
