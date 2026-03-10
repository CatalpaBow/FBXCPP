#include "fbx.h"
#include <fbxsdk.h>
#include <iostream>
#include <string>
#include <set>

namespace {
    void collect_materials_recursive(FbxNode* node, std::set<FbxSurfaceMaterial*>& mats) {
        if (!node) return;

        // ノードにアタッチされているマテリアルをチェック
        int materialCount = node->GetMaterialCount();
        for (int i = 0; i < materialCount; ++i) {
            FbxSurfaceMaterial* mat = node->GetMaterial(i);
            if (mat) {
                mats.insert(mat);
            }
        }

        // 子ノードへ再帰
        for (int i = 0; i < node->GetChildCount(); ++i) {
            collect_materials_recursive(node->GetChild(i), mats);
        }
    }

    bool setup_with_import(FbxManager* manager, FbxScene* scene, const char* fbx_path) {
        std::cout << "[INFO] Start import fbx: " << fbx_path << std::endl;

        FbxIOSettings* ios = FbxIOSettings::Create(manager, IOSROOT);
        manager->SetIOSettings(ios);

        FbxImporter* importer = FbxImporter::Create(manager, "");
        
        if (!importer->Initialize(fbx_path, -1, manager->GetIOSettings())) {
            std::cerr << "Failed to initialize importer." << std::endl;
            return false;
        }

        if (!importer->Import(scene)) {
            std::cerr << "Failed to import scene." << std::endl;
            importer->Destroy();
            return false;
        }

        importer->Destroy();
        std::cout << "[INFO] Success to fbx import" << std::endl;
        return true;
    }

    void disconnect_fbx_texture(FbxScene* scene) {
        std::cout << "[INFO] Start fbx fix process" << std::endl;
        
        FbxNode* root_node = scene->GetRootNode();
        std::set<FbxSurfaceMaterial*> mats;
        
        // 全ノードからユニークなマテリアルを収集
        collect_materials_recursive(root_node, mats);

        for (FbxSurfaceMaterial* mat : mats) {
            // Diffuseプロパティを探す
            FbxProperty prop = mat->FindProperty(FbxSurfaceMaterial::sDiffuse);
            if (prop.IsValid()) {
                int tex_count = prop.GetSrcObjectCount<FbxTexture>();
                
                // Python同様、逆順でループ（削除時のインデックスずれ防止）
                for (int i = tex_count - 1; i >= 0; --i) {
                    FbxTexture* tex = prop.GetSrcObject<FbxTexture>(i);
                    if (tex) {
                        prop.DisconnectSrcObject(tex);
                        
                        // 他にどこにも使われていなければ破棄
                        if (tex->GetDstObjectCount() == 0) {
                            tex->Destroy();
                        }
                    }
                }
            }
        }
    }

    bool export_scene(FbxManager* manager, FbxScene* scene, const char* out_path) {
        FbxExporter* exporter = FbxExporter::Create(manager, "");
        
        if (!exporter->Initialize(out_path, -1, manager->GetIOSettings())) {
            std::cerr << "Failed to initialize exporter." << std::endl;
            return false;
        }

        if (!exporter->Export(scene)) {
            std::cerr << "Failed to export scene." << std::endl;
            exporter->Destroy();
            return false;
        }

        exporter->Destroy();
        std::cout << "[INFO] Success to export fbx" << std::endl;
        return true;
    }
}
namespace fbx_utils {
    void fix_fbx(const std::string& fbx_path, const std::string& output_path) {
        FbxManager* manager = FbxManager::Create();
        FbxScene* scene = FbxScene::Create(manager, "scene");

        try {
            if (setup_with_import(manager, scene, fbx_path.c_str())) {
                disconnect_fbx_texture(scene);
                export_scene(manager, scene, output_path.c_str());
            }
        } catch (...) {
            std::cerr << "An error occurred during FBX processing." << std::endl;
        }

        if (manager) {
            manager->Destroy();
        }
    }
}