#include "hil/tumftm_track.hpp"

#include <gtest/gtest.h>

#include <sstream>
#include <stdexcept>
#include <string>

TEST(TumFtmTrackTest, HeaderPlusTwoDataLinesReturnsTwoPoints) {
    std::istringstream in("# x_m,y_m,w_tr_right_m,w_tr_left_m\n1.0,2.0,6.0,6.0\n3.5,-4.5,5.0,5.0\n");
    const std::vector<hil::Point> track = hil::tumftm::parse_track(in);
    ASSERT_EQ(track.size(), 2u);
    EXPECT_DOUBLE_EQ(track[0].x, 1.0);
    EXPECT_DOUBLE_EQ(track[0].y, 2.0);
    EXPECT_DOUBLE_EQ(track[1].x, 3.5);
    EXPECT_DOUBLE_EQ(track[1].y, -4.5);
}

TEST(TumFtmTrackTest, WidthColumnsAreIgnored) {
    std::istringstream in("1,2,6,6\n");
    const std::vector<hil::Point> track = hil::tumftm::parse_track(in);
    ASSERT_EQ(track.size(), 1u);
    EXPECT_DOUBLE_EQ(track[0].x, 1.0);
    EXPECT_DOUBLE_EQ(track[0].y, 2.0);
}

TEST(TumFtmTrackTest, OnlyXYWithoutWidthColumnsIsAccepted) {
    std::istringstream in("1.0,2.0\n");
    const std::vector<hil::Point> track = hil::tumftm::parse_track(in);
    ASSERT_EQ(track.size(), 1u);
    EXPECT_DOUBLE_EQ(track[0].x, 1.0);
    EXPECT_DOUBLE_EQ(track[0].y, 2.0);
}

TEST(TumFtmTrackTest, EmptyLinesBetweenDataAreSkipped) {
    std::istringstream in("1.0,2.0\n\n\n3.0,4.0\n");
    const std::vector<hil::Point> track = hil::tumftm::parse_track(in);
    ASSERT_EQ(track.size(), 2u);
    EXPECT_DOUBLE_EQ(track[1].x, 3.0);
    EXPECT_DOUBLE_EQ(track[1].y, 4.0);
}

TEST(TumFtmTrackTest, TrailingGarbageAfterNumberThrowsWithLineNumber) {
    std::istringstream in("# header\n1.5abc,2\n");
    try {
        hil::tumftm::parse_track(in);
        FAIL() << "expected std::runtime_error";
    } catch (const std::runtime_error& e) {
        EXPECT_NE(std::string(e.what()).find("line 2"), std::string::npos) << e.what();
    }
}

TEST(TumFtmTrackTest, LineWithSingleNumberThrowsWithLineNumber) {
    std::istringstream in("1.0,2.0\n5.0\n");
    try {
        hil::tumftm::parse_track(in);
        FAIL() << "expected std::runtime_error";
    } catch (const std::runtime_error& e) {
        EXPECT_NE(std::string(e.what()).find("line 2"), std::string::npos) << e.what();
    }
}

TEST(TumFtmTrackTest, OnlyHeaderThrows) {
    std::istringstream in("# x_m,y_m,w_tr_right_m,w_tr_left_m\n");
    EXPECT_THROW(hil::tumftm::parse_track(in), std::runtime_error);
}

TEST(TumFtmTrackTest, WindowsLineEndingsAreAccepted) {
    std::istringstream in("# header\r\n1.0,2.0\r\n3.0,4.0,5.0,5.0\r\n");
    const std::vector<hil::Point> track = hil::tumftm::parse_track(in);
    ASSERT_EQ(track.size(), 2u);
    EXPECT_DOUBLE_EQ(track[0].y, 2.0);
    EXPECT_DOUBLE_EQ(track[1].y, 4.0);
}
