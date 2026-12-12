//
// Created by Леонид Наумов on 12.12.2026.
//

#ifndef MIPT_CPP_PROJECT1_USERID_HPP
#define MIPT_CPP_PROJECT1_USERID_HPP

class UserId final {
private:
  int id_;
public:
  explicit UserId(int id = 0);
  int GetId() const;
  bool operator==(const UserId& other) const;
  bool operator<(const UserId& other) const;
  bool IsGuest()  const;
};

#endif // MIPT_CPP_PROJECT1_USERID_HPP
