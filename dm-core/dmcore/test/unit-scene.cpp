
//#define DM_BUILD_WITH_TESTS

#ifdef DM_BUILD_WITH_TESTS

//#define CATCH_CONFIG_MAIN
////#include "../external/catch2/catch.hpp"
//
//#include "../include/dm_core.h"
//
//
//TEST_CASE("saveload")
//{
//    SECTION("save")
//    {
//        //dm_scene* scene = new dm_scene();
//
//       // node *root = create_node("hello_root_node");
//       // node *child_1 = create_node("hello_child_node", idendity_transform, root);
//       // dm_scene_add_node(scene, root);
//       // dm_scene_add_node(scene, child_1);
//
//       // save_scene("../data/save.json", scene, false);
//    }
//}
//
//TEST_CASE("createscene")
//{
//	SECTION("create")
//	{
//		//Scene = new dm_scene();
//		//Scene->name = "My Test Scene 4";
//
//		//dm_scene* Scene2 = new dm_scene();	// for roundtrip test
//
//
//		//node* RootNode = create_node("Root_Node", FTransform::Identity);
//		//node* ChildNode = create_node("Child_Node", FTransform::Identity, RootNode);
//		//node* ChildNode2 = create_node("Child_Node", FTransform::Identity, RootNode);
//
//		//ChildNode->transform = FTransform(FVector(0.1f, 10.3f, 999999.94432f));
//
//		//dm_scene_add_node(Scene, RootNode);
//		//dm_scene_add_node(Scene, ChildNode);
//		//dm_scene_add_node(Scene, ChildNode2);
//
//		//node* RootJoint = dm_scene_add_joint(Scene, "Joint", FTransform::Identity);
//		//node* ChildJoint = dm_scene_add_joint(Scene, "Joint", FTransform::Identity, RootJoint);
//
//		//for (int i = 0; i < 10; ++i) {
//		//	node *nd = create_node("hello", FTransform::Identity);
//		//	dm_scene_add_node(Scene, nd);
//
//		//}
//
//		//FString filepath = FPaths::Combine(*FPaths::ProjectDir(), *FString("Export/dmcore"));
//		//FString file1 = filepath + "/test.dm";
//
//		//save_scene(file1, Scene, false);
//
//		//// roundtrip test:
//		//load_scene(file1, Scene2, false);
//
//		////delete_node(ChildNode2, true);
//		//node* node_to_remove = dm_scene_find_node(Scene2, ChildNode2->name);
//		//if (node_to_remove) {
//		//	dm_scene_remove_node(Scene2, node_to_remove);
//		//}
//		//FString file2 = filepath + "/test_out.dm";
//		//save_scene(file2, Scene2, false);
//	}
//}
#endif // DM_BUILD_WITH_TESTS
