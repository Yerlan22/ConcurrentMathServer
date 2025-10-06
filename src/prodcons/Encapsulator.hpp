// Copyright 2021 Cquest
#ifndef ENCAPSULATOR_HPP
#define ENCAPSULATOR_HPP
/**
 * @brief Generic class Encapsulator that encapsulates four objects of different
 * types.
 *
 * @tparam PackageOne Type of the first object.
 * @tparam PackageTwo Type of the second object.
 * @tparam PackageThree Type of the third object.
 * @tparam PackageFour Type of the fourth object.
 */
template <typename PackageOne, typename PackageTwo, typename PackageThree,
          typename PackageFour>
class Encapsulator {
 private:
  PackageOne first;  ///< First object of type PackageOne.
  PackageTwo second;  ///< Second object of type PackageTwo.
  PackageThree third;  ///< Third object of type PackageThree.
  PackageFour fourth;  ///< Fourth object of type PackageFour.

 public:
  /**
   * @brief Constructor that initializes four objects. If only two objects are
   * provided, the third and fourth objects are initialized to false.
   *
   * @param firstObj Object of the first type.
   * @param secondObj Object of the second type.
   * @param thirdObj Object of the third type (optional, default is false).
   * @param fourthObj Object of the fourth type (optional, default is false).
   */
  Encapsulator(const PackageOne &firstObj, const PackageTwo &secondObj,
               const PackageThree &thirdObj = false,
               const PackageFour &fourthObj = false)
      : first(firstObj), second(secondObj), third(thirdObj), fourth(fourthObj) {
  }

  /**
   * @brief Gets the first object.
   *
   * @return Returns a copy of the first object.
   */
  PackageOne getFirst() const { return first; }

  /**
   * @brief Gets the second object.
   *
   * @return Returns a copy of the second object.
   */
  PackageTwo getSecond() const { return second; }

  /**
   * @brief Gets the third object.
   *
   * @return Returns a copy of the third object.
   */
  PackageThree getThird() const { return third; }

  /**
   * @brief Gets the fourth object.
   *
   * @return Returns a copy of the fourth object.
   */
  PackageFour getFourth() const { return fourth; }

  /**
   * @brief Equality operator to compare two Encapsulator objects.
   *
   * @param other The other Encapsulator object to compare with.
   * @return True if all four objects are equal, false otherwise.
   */
  bool operator==(const Encapsulator &other) const {
    return (first == other.first) && (second == other.second) &&
           (third == other.third) && (fourth == other.fourth);
  }
};

#endif  // ENCAPSULATOR_HPP
