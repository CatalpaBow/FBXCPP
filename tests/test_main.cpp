#include "gtest/gtest.h"
#include "fbx.h"
#include <filesystem>
using namespace std;

TEST(test_add,fbx){
  //FBX with some textures attached.
  std::string input = "../../tests/fixtures/input.fbx";
  std::string output = "../../tests/fixtures/output.fbx";

  fbx_utils::fix_fbx(input, output);
  EXPECT_TRUE(std::filesystem::exists(output));
}
