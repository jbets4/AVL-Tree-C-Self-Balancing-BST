//
// //Name: Joshua
// //UFID: 24098312
//
// #include <catch2/catch_test_macros.hpp>
// #include <catch2/catch_approx.hpp>
// #include <string>
// #include <sstream>
// #include <vector>
// #include "AVL.h"
// #include <iostream>
//
// // Helper to capture inorder output as a string
// static std::string captureInorder(AVL& tree) {
//     std::ostringstream oss;
//     auto* oldBuf = std::cout.rdbuf(oss.rdbuf());
//     tree.printInorder(std::cout);
//     std::cout.rdbuf(oldBuf);
//     return oss.str();
// }
//
// /* ------------------------------
//    1) Invalid commands / bad data
//    ------------------------------ */
// TEST_CASE("Invalid inserts (5 bad cases)", "[invalid]") {
//     AVL t;
//     REQUIRE_FALSE(t.insert("A11y","45679999"));    // name contains digits
//     REQUIRE_FALSE(t.insert("Alice","1234567"));    // too short
//     REQUIRE_FALSE(t.insert("Bob","123456789"));    // too long
//     REQUIRE_FALSE(t.insert("Carol","12AB5678"));   // ID contains letters
//     REQUIRE_FALSE(t.insert("D@ve","87654321"));    // name has symbol
// }
//
// /* ------------------------------
//    2) Edge cases for operations
//    ------------------------------ */
// TEST_CASE("Edge cases for search/remove", "[edge]") {
//     AVL t;
//     // remove on empty tree
//     REQUIRE_FALSE(t.remove("00000000"));
//
//     // search for non-existent ID
//     std::string nm;
//     REQUIRE_FALSE(t.searchId("11111111", nm));
//
//     // removeInorder on empty tree
//     REQUIRE_FALSE(t.removeInorder(0));
// }
//
// /* ------------------------------
//    3) Rotation checks
//    ------------------------------ */
// TEST_CASE("All four AVL rotations", "[rotations]") {
//     {   // LL rotation
//         AVL t;
//         REQUIRE(t.insert("A","10000000"));
//         REQUIRE(t.insert("B","10000001"));
//         REQUIRE(t.insert("C","10000002"));
//         REQUIRE(captureInorder(t) == "A, B, C\n");
//     }
//     {   // RR rotation
//         AVL t;
//         REQUIRE(t.insert("Z","30000002"));
//         REQUIRE(t.insert("Y","30000001"));
//         REQUIRE(t.insert("X","30000000"));
//         REQUIRE(captureInorder(t) == "X, Y, Z\n");
//     }
//     {   // LR rotation
//         AVL t;
//         REQUIRE(t.insert("L","30000002"));
//         REQUIRE(t.insert("M","30000000"));
//         REQUIRE(t.insert("N","30000001"));
//         REQUIRE(captureInorder(t) == "M, N, L\n");
//     }
//     {   // RL rotation
//         AVL t;
//         REQUIRE(t.insert("R","40000000"));
//         REQUIRE(t.insert("Q","40000002"));
//         REQUIRE(t.insert("P","40000001"));
//         REQUIRE(captureInorder(t) == "R, P, Q\n");
//     }
// }
//
// /* ------------------------------
//    4) Deletion scenarios
//       leaf / one-child / two-child
//    ------------------------------ */
// TEST_CASE("Deletion cases", "[deletion]") {
//     AVL t;
//
//     // setup
//     REQUIRE(t.insert("C","30000000"));
//     REQUIRE(t.insert("A","10000000"));
//     REQUIRE(t.insert("B","20000000"));
//     REQUIRE(t.insert("D","40000000"));
//     REQUIRE(t.insert("E","35000000")); // child of D
//
//     std::string nm;
//
//     // leaf removal
//     REQUIRE(t.remove("35000000"));
//     REQUIRE_FALSE(t.searchId("35000000", nm));
//
//     // one-child removal
//     REQUIRE(t.remove("10000000"));
//     REQUIRE_FALSE(t.searchId("10000000", nm));
//
//     // prepare for two-child removal
//     REQUIRE(t.insert("F","45000000"));
//     REQUIRE(t.insert("G","37500000"));
//     REQUIRE(t.remove("40000000")); // node with two children
//     REQUIRE_FALSE(t.searchId("40000000", nm));
// }
//
// /* ------------------------------
//    5) Bulk insert & delete
//    ------------------------------ */
// TEST_CASE("Bulk insert 100, remove 10, verify count", "[bulk]") {
//     AVL t;
//
//     // insert 100 sequential IDs
//     for(int i=0;i<100;++i){
//         std::string id = std::to_string(10000000+i);
//         REQUIRE(t.insert("Name", id));
//     }
//
//     // remove 10 selected IDs
//     std::vector<int> toRemove = {3,17,25,31,42,56,63,74,88,99};
//     for(int x: toRemove){
//         std::string id = std::to_string(10000000+x);
//         REQUIRE(t.remove(id));
//     }
//
//     // verify only 90 remain
//     int count = 0;
//     std::string nm;
//     for(int i=0;i<100;++i){
//         std::string id = std::to_string(10000000+i);
//         if(t.searchId(id, nm)) ++count;
//     }
//     REQUIRE(count == 90);
// }
