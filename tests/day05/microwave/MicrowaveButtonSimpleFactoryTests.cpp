#include <gtest/gtest.h>

#include "day05/microwave/MicrowaveButtonSimpleFactory.h"


TEST(MicrowaveButtonSimpleFactory_Tests, ShouldCreateAppendButton) {
  // When
  auto built = MicrowaveButtonSimpleFactory::create("[12]");

  // Then
  auto result = dynamic_cast<AppendButton*>(built.get());
  EXPECT_EQ(result != nullptr , true);
  EXPECT_EQ(result->getValue() , 12);
  
}

TEST(MicrowaveButtonSimpleFactory_Tests, ShouldCreateMultiplyButton) {
  // When
  auto built = MicrowaveButtonSimpleFactory::create("[*2]");
  
  // Then
  auto result = dynamic_cast<MultiplyButton*>(built.get());
  EXPECT_EQ(result != nullptr , true);
  EXPECT_EQ(result->getValue() , 2);
}

TEST(MicrowaveButtonSimpleFactory_Tests, ShouldCreateDivideButton) {
  // When
  auto built = MicrowaveButtonSimpleFactory::create("[/4]");
  
  // Then
  auto result = dynamic_cast<DivideButton*>(built.get());
  EXPECT_EQ(result != nullptr , true);
  EXPECT_EQ(result->getValue() , 4);
}

TEST(MicrowaveButtonSimpleFactory_Tests, ShouldCreateReplaceAllButton) {
  // When
  auto built = MicrowaveButtonSimpleFactory::create("[2->5]");
  
  // Then
  auto result = dynamic_cast<ReplaceAllButton*>(built.get());
  EXPECT_EQ(result != nullptr , true);
  EXPECT_EQ(result->getTarget() , '2');
  EXPECT_EQ(result->getValue() , '5');
}

TEST(MicrowaveButtonSimpleFactory_Tests, ShouldCreateOctalButton) {
  // When
  auto built = MicrowaveButtonSimpleFactory::create("[oct]");
  
  // Then
  auto result = dynamic_cast<OctalButton*>(built.get());
  EXPECT_EQ(result != nullptr , true);
}

TEST(MicrowaveButtonSimpleFactory_Tests, ShouldCreateBackspaceButton) {
  // When
  auto built = MicrowaveButtonSimpleFactory::create("[bksp]");
  
  // Then
  auto result = dynamic_cast<BackspaceButton*>(built.get());
  EXPECT_EQ(result != nullptr , true);
}

