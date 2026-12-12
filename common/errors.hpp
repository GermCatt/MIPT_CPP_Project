#pragma once

#include <stdexcept>
#include <string>

class CommonError : public std::runtime_error {
 public:
  explicit CommonError(const std::string& message)
      : std::runtime_error(message) {}
};

class InvalidArgumentError : public CommonError {
 public:
  explicit InvalidArgumentError(const std::string& message)
      : CommonError(message) {}
};

class NullDependencyError : public InvalidArgumentError {
 public:
  explicit NullDependencyError(const std::string& message)
      : InvalidArgumentError(message) {}
};

class ValidationFailError : public CommonError {
 public:
  explicit ValidationFailError(const std::string& message)
      : CommonError(message) {}
};

class InvalidUserNameError : public ValidationFailError {
 public:
  explicit InvalidUserNameError(const std::string& message)
      : ValidationFailError(message) {}
};

class GameError : public CommonError {
 public:
  explicit GameError(const std::string& message)
      : CommonError(message) {}
};

class InvalidPositionError : public GameError {
 public:
  explicit InvalidPositionError(const std::string& message)
      : GameError(message) {}
};

class AlreadyShotError : public GameError {
 public:
  explicit AlreadyShotError(const std::string& message)
      : GameError(message) {}
};

class GameStateError : public GameError {
 public:
  explicit GameStateError(const std::string& message)
      : GameError(message) {}
};

class StorageError : public CommonError {
 public:
  explicit StorageError(const std::string& message)
      : CommonError(message) {}
};

class DuplicateKeyError : public StorageError {
 public:
  explicit DuplicateKeyError(const std::string& message)
      : StorageError(message) {}
};

class KeyNotFoundError : public StorageError {
 public:
  explicit KeyNotFoundError(const std::string& message)
      : StorageError(message) {}
};

class ValueNotFoundError : public StorageError {
 public:
  explicit ValueNotFoundError(const std::string& message)
      : StorageError(message) {}
};

class AuthorizationError : public CommonError {
 public:
  explicit AuthorizationError(const std::string& message)
      : CommonError(message) {}
};

class UserAlreadyExistsError : public AuthorizationError {
 public:
  explicit UserAlreadyExistsError(const std::string& message)
      : AuthorizationError(message) {}
};

class AuthenticationFailedError : public AuthorizationError {
 public:
  explicit AuthenticationFailedError(const std::string& message)
      : AuthorizationError(message) {}
};

class ContainerError : public CommonError {
 public:
  explicit ContainerError(const std::string& message)
      : CommonError(message) {}
};

class ContainerRegistrationError : public ContainerError {
 public:
  explicit ContainerRegistrationError(const std::string& message)
      : ContainerError(message) {}
};

class ContainerResolutionError : public ContainerError {
 public:
  explicit ContainerResolutionError(const std::string& message)
      : ContainerError(message) {}
};

class MatrixError : public CommonError {
 public:
  explicit MatrixError(const std::string& message)
      : CommonError(message) {}
};

class InvalidMatrixSizeError : public MatrixError {
 public:
  explicit InvalidMatrixSizeError(const std::string& message)
      : MatrixError(message) {}
};

class InvalidBiasSizeError : public MatrixError {
 public:
  explicit InvalidBiasSizeError(const std::string& message)
      : MatrixError(message) {}
};


class NeuroError : public CommonError {
 public:
  explicit NeuroError(const std::string& message)
      : CommonError(message) {}
};

class IncorrectDenseLayerError : public NeuroError {
 public:
  explicit IncorrectDenseLayerError(const std::string& message)
      : NeuroError(message) {}
};

class IncorrectSizesError : public NeuroError {
 public:
  explicit IncorrectSizesError(const std::string& message)
      : NeuroError(message) {}
};

class InvalidValueError : public NeuroError {
 public:
  explicit InvalidValueError(const std::string& message)
      : NeuroError(message) {}
};

class ModelLoadError : public NeuroError {
 public:
  explicit ModelLoadError(const std::string& message)
      : NeuroError(message) {}
};