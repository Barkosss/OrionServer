#include "downloadHandler.hpp"

#include "../utils/config.hpp"
#include "../utils/logger.hpp"
#include "../utils/validation.hpp"
#include "../server/routeRegistrar.hpp"

#include <span>
#include <memory>
#include <vector>
#include <iomanip>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <filesystem>
#include <openssl/evp.h>
#include <nlohmann/json.hpp>
#include <boost/uuid/uuid.hpp>
#include <boost/uuid/uuid_io.hpp>
#include <boost/uuid/uuid_generators.hpp>

namespace {
boost::uuids::random_generator generator;

// curl -X POST http://localhost:54322/api/download -H "Content-Type: application/json" -d '{"files":[{"filename":"example.jar","download":{"type":"chunks","ranges":[{"from":0,"count":3},{"from":10,"count":2}]}}]}'

struct FileChunk {
    std::string chunk_id;
    size_t chunk_size;
    std::string chunk_hash;
    std::vector<char> data;

    void debug_print() {
        Logger::getInstance().debug(std::format("chunk_id={}\nchunk_size={}\nchunk_hash={}", chunk_id, chunk_size, chunk_hash));
    }
};

struct File {
    std::string file_id;
    std::string filename;
    size_t file_size;
    std::string file_hash;
    std::vector<FileChunk> chunks;
};

File getFile(const nlohmann::json& file);
FileChunk getFileChunk(std::span<const char> buffer);
std::vector<FileChunk> getFileChunks(const std::filesystem::path path, const std::vector<nlohmann::json> rangeChunks);
std::string getFileHash(const std::filesystem::path& path);

void downloadHandler(const Request& request, Response& response) {
    nlohmann::json body;
    try {
        body = nlohmann::json::parse(request.body());

    } catch (const nlohmann::json::parse_error& ex) {
        Logger::getInstance().warning(std::format("Failed to parse request body: {}", ex.what()));
        response.result(http::status::bad_request);
        response.set(http::field::content_type, "text/plain");
        response.body() = "Invalid JSON format in request body.\n";
        response.prepare_payload();
        return;

    } catch (const std::exception& ex) {
        Logger::getInstance().error(std::format("Unexpected error while parsing request body: {}", ex.what()));
        response.result(http::status::internal_server_error);
        response.set(http::field::content_type, "text/plain");
        response.body() = "Internal server error while processing request.\n";
        response.prepare_payload();
        return;
    }

    if (auto valid = validate(body, nullptr); !valid.isValid) {
        Logger::getInstance().warning(std::format("Invalid request body: {}", valid.message));
        response.result(http::status::unprocessable_entity);
        response.set(http::field::content_type, "text/plain");
        response.body() = valid.message;
        response.prepare_payload();
        return;
    }

    std::vector<nlohmann::json> files = body["files"];
    std::vector<File> downloadFiles;

    Logger::getInstance().info(std::format("Preparing {} files for download", files.size()));
    for (const auto& file : files) {
        downloadFiles.push_back(getFile(file));
    }
    Logger::getInstance().info(std::format("Prepared {} files for download", downloadFiles.size()));

    // TODO: Сделать взаимодействие с протоколом
    std::string data = "";
    for (const File& file : downloadFiles) {
        // TODO: Implement logic to read file data and append to the response body
    }
    Logger::getInstance().debug(std::format("Total download data size: {} bytes", data.size()));

    Logger::getInstance().info(std::format("Prepared {} files for download", downloadFiles.size()));
    response.result(http::status::ok);
    response.set(http::field::content_type, "application/octet-stream");
    response.content_length(data.size());
    response.body() = std::move(data);
    response.prepare_payload();
}

File getFile(const nlohmann::json& data) {
    File file;
    std::string file_id = boost::uuids::to_string(generator());
    const auto modsDirectory = Config::getInstance().get<std::string>("mods.directory");

    try {
        file.filename = data["filename"].get<std::string>();;
        file.file_size = std::filesystem::file_size(std::filesystem::path(modsDirectory) / file.filename);
        file.file_hash = getFileHash(std::filesystem::path(modsDirectory) / file.filename);
        file.chunks = getFileChunks(std::filesystem::path(modsDirectory) / file.filename, data["ranges"]);
    } catch (const std::filesystem::filesystem_error &ex) {
        Logger::getInstance().error(std::format("Filesystem not found file {}: {}", file.filename, ex.what()));
        return File{};
    }

    // TODO: Implement logic to read file data and populate the chunks with actual data

    Logger::getInstance().debug(std::format("Prepared file for download: {} (ID: {}, Size: {}, Hash: {})", file.filename, file_id, file.file_size, file.file_hash));
    return file;
}

std::vector<FileChunk> getFileChunks(const std::filesystem::path path, const std::vector<nlohmann::json> rangeChunks) {
    // TODO: Implement logic to read file data and populate the chunks with actual data
    std::ifstream file(path, std::ios::binary);
    std::vector<FileChunk> chunks;

    const size_t chunkSize = Config::getInstance().getChunkSize();
    for (const auto chunk : rangeChunks) {
        uint32_t chunkFrom = chunk["from"];
        uint32_t chunkCount = chunk["count"];

        if (!chunkCount) {
            return std::vector<FileChunk>();
        }

        const size_t bufferSize = chunkSize * chunkCount;
        std::vector<char> buffer(bufferSize);

        file.seekg(chunkSize * chunkFrom, std::ios::beg);
        file.read(buffer.data(), static_cast<std::streamsize>(buffer.size()));

        const size_t bytesRead = static_cast<size_t>(file.gcount());

        buffer.resize(bytesRead);
        
        FileChunk fileChunk = getFileChunk(buffer);
        chunks.push_back(fileChunk);
    }

    return chunks;
}

FileChunk getFileChunk(std::span<const char> buffer) {
    FileChunk fChunk;

    fChunk.chunk_id = "1";
    fChunk.chunk_size = buffer.size();
    fChunk.chunk_hash = "123";
    fChunk.data.assign(buffer.begin(), buffer.end());

    fChunk.debug_print();
    return fChunk;
}

std::string getFileHash(const std::filesystem::path& path) {
    // TODO: Remake
    Logger::getInstance().debug(std::format("Computing SHA256 hash for file: {}", path.string()));

    std::ifstream file(path, std::ios::binary);

    if (!file.is_open()) {
        throw std::runtime_error(std::format("Failed to open file: {}", path.string()));
    }

    using EVPContext = std::unique_ptr<EVP_MD_CTX, decltype(&EVP_MD_CTX_free)>;

    EVPContext context(EVP_MD_CTX_new(), EVP_MD_CTX_free);

    if (!context) {
        throw std::runtime_error("Failed to create SHA256 context");
    }

    if (EVP_DigestInit_ex(context.get(), EVP_sha256(), nullptr) != 1) {
        throw std::runtime_error("Failed to initialize SHA256");
    }

    constexpr size_t BUFFER_SIZE = 64 * 1024;
    std::array<char, BUFFER_SIZE> buffer{};

    while (true) {
        file.read(buffer.data(), buffer.size());

        const std::streamsize bytesRead = file.gcount();

        if (bytesRead > 0) {
            if (EVP_DigestUpdate(context.get(), buffer.data(), static_cast<size_t>(bytesRead)) != 1) {
                throw std::runtime_error("Failed to update SHA256");
            }
        }

        if (file.eof()) {
            break;
        }

        if (file.fail()) {
            throw std::runtime_error(std::format("Failed to read file: {}", path.string()));
        }
    }

    std::array<unsigned char, EVP_MAX_MD_SIZE> hash{};
    unsigned int hashLength = 0;

    if (EVP_DigestFinal_ex(context.get(), hash.data(), &hashLength) != 1) {
        throw std::runtime_error("Failed to finalize SHA256");
    }

    std::stringstream result;
    for (unsigned int i = 0; i < hashLength; ++i) {
        result << std::hex << std::setw(2) << std::setfill('0') << static_cast<unsigned int>(hash[i]);
    }

    Logger::getInstance().debug(std::format("Computed SHA256 hash for file {}: {}", path.string(), result.str()));
    return result.str();
}

const RouteRegistrar registrar{http::verb::post, "/api/download", downloadHandler};

} // namespace