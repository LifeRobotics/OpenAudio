#include <TagList.h>
#include <unity.h>

using namespace openaudio;

static TagId tag(const char *hex) {
  TagId id;
  TEST_ASSERT_TRUE_MESSAGE(TagId::fromHex(hex, id), hex);
  return id;
}

// The example from docs/architecture.md section 6.2
static const char *EXAMPLE =
    "# type, tag ID, folder, track, note\n"
    "token, 04A1B2C3, 01, 003, Wheels on the bus\n"
    "card,  1F2E3D4C, 02, ,    Bedtime album\n";

// FR-004, FR-045
void test_reads_the_documented_example() {
  TagList list;
  std::vector<TagListError> errors;
  TEST_ASSERT_TRUE(list.load(EXAMPLE, errors));
  TEST_ASSERT_EQUAL(2, list.size());

  const TagEntry *token = list.find(tag("04A1B2C3"));
  TEST_ASSERT_NOT_NULL(token);
  TEST_ASSERT_TRUE(token->type == TagType::Token);
  TEST_ASSERT_EQUAL_UINT8(1, token->folder);
  TEST_ASSERT_EQUAL_UINT8(3, token->track);
  TEST_ASSERT_EQUAL_STRING("Wheels on the bus", token->note.c_str());

  const TagEntry *card = list.find(tag("1f2e3d4c"));
  TEST_ASSERT_NOT_NULL(card);
  TEST_ASSERT_TRUE(card->type == TagType::Card);
  TEST_ASSERT_EQUAL_UINT8(2, card->folder);

  TEST_ASSERT_NULL(list.find(tag("00000000")));
}

void test_windows_text_blank_lines_and_missing_note() {
  TagList list;
  std::vector<TagListError> errors;
  TEST_ASSERT_TRUE(list.load("\xEF\xBB\xBFtoken,04A1B2C3,1,3\r\n\r\n"
                             "card,1F2E3D4C,2\r\n"
                             "token,04A1B2C3D4E5F6,97,255,One, two, three",
                             errors));
  TEST_ASSERT_EQUAL(3, list.size());
  TEST_ASSERT_EQUAL_STRING("One, two, three",
                           list.find(tag("04A1B2C3D4E5F6"))->note.c_str());
}

// FR-040: the adult must be told what is wrong, and lose nothing.
void test_errors_give_the_line_and_keep_the_old_list() {
  TagList list;
  std::vector<TagListError> errors;
  TEST_ASSERT_TRUE(list.load(EXAMPLE, errors));
  TEST_ASSERT_FALSE(list.load("token, 11111111, 01, 001\n"
                              "\n"
                              "tokn, 22222222, 01, 001\n"
                              "token, 11111111, 01, 002\n",
                              errors));
  TEST_ASSERT_EQUAL(2, errors.size());
  TEST_ASSERT_EQUAL_UINT16(3, errors[0].line);
  TEST_ASSERT_EQUAL_UINT16(4, errors[1].line);
  TEST_ASSERT_EQUAL_STRING("this tag is already in the list",
                           errors[1].message.c_str());
  TEST_ASSERT_EQUAL(2, list.size());
  TEST_ASSERT_NOT_NULL(list.find(tag("04A1B2C3")));
}

void test_bad_lines_are_refused() {
  const char *bad[] = {
      "token",
      "token, 04A1B2C3",
      "token, 04A1B2, 01, 001",         // Tag ID too short
      "token, 04A1B2CG, 01, 001",       // Not hex
      "token, 04A1B2C3, 00, 001",       // Folder too low
      "token, 04A1B2C3, 98, 001",       // System sounds, DD-021
      "token, 04A1B2C3, 99, 001",       // Radio songs, DD-021
      "token, 04A1B2C3, 01",            // No track
      "token, 04A1B2C3, 01, 000",
      "token, 04A1B2C3, 01, 256",
      "token, 04A1B2C3, 01, -1",
      "token, 04A1B2C3, 01, 1x",
      "card, 04A1B2C3, 01, 001, Note",  // A card has no track
  };
  for (size_t i = 0; i < sizeof(bad) / sizeof(bad[0]); i++) {
    TagList list;
    std::vector<TagListError> errors;
    TEST_ASSERT_FALSE_MESSAGE(list.load(bad[i], errors), bad[i]);
    TEST_ASSERT_EQUAL(1, errors.size());
  }
}

void test_ids_of_different_lengths_do_not_match() {
  TEST_ASSERT_FALSE(tag("04A1B2C3") == tag("04A1B2C3000000"));
  TEST_ASSERT_EQUAL_STRING("04A1B2C3D4E5F6",
                           tag("04a1b2c3d4e5f6").toHex().c_str());
}

static void runTests() {
  RUN_TEST(test_reads_the_documented_example);
  RUN_TEST(test_windows_text_blank_lines_and_missing_note);
  RUN_TEST(test_errors_give_the_line_and_keep_the_old_list);
  RUN_TEST(test_bad_lines_are_refused);
  RUN_TEST(test_ids_of_different_lengths_do_not_match);
}

#include "../run_tests.h"
