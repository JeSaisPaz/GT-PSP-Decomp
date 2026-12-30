// What src/xatlas.rs calls.
#include "xatlas.h"

extern "C" {

xatlas::Atlas* carpaint_atlas_new() { return xatlas::Create(); }
void carpaint_atlas_free(xatlas::Atlas* atlas) { xatlas::Destroy(atlas); }

bool carpaint_atlas_add(xatlas::Atlas* atlas, const float* positions, const float* normals, uint32_t vertices, const uint32_t* indices, uint32_t count) {
    xatlas::MeshDecl mesh;
    mesh.vertexPositionData = positions;
    mesh.vertexNormalData = normals;
    mesh.vertexCount = vertices;
    mesh.vertexPositionStride = mesh.vertexNormalStride = 3 * sizeof(float);
    mesh.indexData = indices;
    mesh.indexCount = count;
    mesh.indexFormat = xatlas::IndexFormat::UInt32;
    return xatlas::AddMesh(atlas, mesh) == xatlas::AddMeshError::Success;
}

// The number of pictures it takes.
uint32_t carpaint_atlas_lay_out(xatlas::Atlas* atlas, uint32_t* width, uint32_t* height) {
    xatlas::ChartOptions charts;
    charts.fixWinding = true;
    charts.maxCost = 4.0f;
    charts.normalSeamWeight = 2.0f;
    xatlas::PackOptions packing;
    packing.padding = 4;
    xatlas::Generate(atlas, charts, packing);
    *width = atlas->width;
    *height = atlas->height;
    return atlas->atlasCount;
}

uint32_t carpaint_atlas_mesh(const xatlas::Atlas* atlas, uint32_t mesh, const xatlas::Vertex** vertices, uint32_t* vertex_count, const uint32_t** indices, uint32_t* index_count) {
    if (mesh < atlas->meshCount) {
        const xatlas::Mesh& is = atlas->meshes[mesh];
        *vertices = is.vertexArray;
        *vertex_count = is.vertexCount;
        *indices = is.indexArray;
        *index_count = is.indexCount;
    }
    return atlas->meshCount;
}

}
