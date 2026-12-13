#include "manifestHandler.hpp"

#include "utils/rules.hpp"
#include "utils/logger.hpp"
#include "utils/config.hpp"
#include "../server/routeRegistrar.hpp"

#include <iostream>
#include <fstream>
#include <filesystem>

namespace {
namespace fs = std::filesystem;

struct FileHash {
    std::string file_hash;
    std::vector<std::string> chunks_hashes;
};

FileHash getFileHashes(const std::string& filePath);

void manifestHandler(const Request& request, Response& response) {
    std::string modsPath = Config::getInstance().get<std::string>("mods.directory");
    const uint32_t CHUNK_SIZE = Config::getInstance().getChunkSize();

    if (modsPath.empty()) {
        response.result(http::status::internal_server_error);
        response.set(http::field::content_type, "text/plain");
        response.body() = "The server has no configuration set up.\n";
        response.prepare_payload();
        return;
    }

    std::vector<nlohmann::json> manifestFiles;

    for (const auto& file : fs::directory_iterator(modsPath)) {
        nlohmann::json manifestFile;
        FileHash hashes = getFileHashes(file.path().string());
        manifestFile["filename"] = file.path().filename().string();
        manifestFile["hash"] = hashes.file_hash;
        manifestFile["size"] = fs::file_size(file.path());

        manifestFile["chunk_count"] = hashes.chunks_hashes.size();
        manifestFile["chunk_hashes"] = hashes.chunks_hashes;

        manifestFiles.push_back(manifestFile);
    }

    nlohmann::json manifest;
    manifest["chunk_size"] = CHUNK_SIZE;
    manifest["files"] = manifestFiles;

    response.result(http::status::ok);
    response.set(http::field::content_type, "application/json");
    response.body() = manifest.dump();
    response.prepare_payload();
}

FileHash getFileHashes(const std::string& filePath) {
    // Get full hash of file
    std::ifstream file(filePath, std::ios::binary);
    std::string fileHash;
    if (!file.is_open()) {
        Logger::getInstance().error(std::format("Error opening file: {}", filePath));
        return FileHash("", std::vector<std::string>());
    }

    // Get chunks hashes of file
    const uint32_t CHUNK_SIZE = Config::getInstance().getChunkSize();
    std::vector<std::string> chunkHashes;
    // TODO...

    file.close();
    return FileHash(fileHash, chunkHashes);

    // const uint32_t CHUNK_SIZE = Config::getInstance().getChunkSize();
    // std::vector<std::string> chunkHashes;

    // std::ifstream file(filePath, std::ios::binary);

    // if (!file.is_open()) {
    //     Logger::getInstance().error(std::format("Error opening file: {}", filePath));
    //     return FileHash(chunkHashes);
    // }

    // std::vector<char> buffer(CHUNK_SIZE);
    // while (file.read(buffer.data(), buffer.size()) || file.gcount() > 0) {
    //     std::string chunkData(buffer.data(), file.gcount());
    //     std::string chunkHash = std::to_string(std::hash<std::string>{}(chunkData));
    //     chunkHashes.push_back(chunkHash);
    // }

    // file.close();
    // return chunkHashes;
}

const RouteRegistrar registrar{http::verb::post, "/api/manifest", manifestHandler};

}