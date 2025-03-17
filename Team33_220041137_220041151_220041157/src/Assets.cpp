#include <cassert>
#include <fstream>
#include <iostream>
#include "Assets.h"
#include "FileUtils.h"
#include <SFML/Audio/SoundBuffer.hpp>

Assets::Assets() = default;

void Assets::loadFromFile(const std::string &path)
{
    const auto filePath = getFullPath(path);
    std::cout << "Config file: " << filePath << "\n";

    std::ifstream file(filePath);
    if (!file)
    {
        std::cerr << "Could not load " << path << " file!\n";
        throw std::runtime_error("Failed to load assets file: " + path);
    }

    std::string assetType;
    while (file >> assetType)
    {
        if (assetType == "Texture")
        {
            std::string name, imageFile;
            file >> name >> imageFile;
            addTexture(name, imageFile);
        }
        else if (assetType == "Animation")
        {
            std::string animationName, texName;
            int frames, speed;
            file >> animationName >> texName >> frames >> speed;
            const sf::Texture &tex = getTexture(texName);
            addAnimation(animationName, Animation(animationName, tex, frames, speed));
        }
        else if (assetType == "Font")
        {
            std::string fontName, fontPath;
            file >> fontName >> fontPath;
            addFont(fontName, fontPath);
        }
        else if (assetType == "Sound")
        {
            std::string soundName, soundPath;
            file >> soundName >> soundPath;
            addSound(soundName, soundPath);
        }
        else
        {
            std::cerr << "Incorrect asset type: " << assetType << "\n";
            throw std::runtime_error("Unknown asset type: " + assetType);
        }
    }
}

void Assets::addTexture(const std::string &name, const std::string &path)
{
    const auto fullPath = getFullPath(path);
    sf::Texture texture;
    if (!texture.loadFromFile(fullPath))
    {
        std::cerr << "Error: Could not load image: " << fullPath << "\n";
        throw std::runtime_error("Failed to load texture: " + fullPath);
    }
    m_textureMap[name] = texture;
}

void Assets::addAnimation(const std::string &name, const Animation &animation)
{
    m_animationMap[name] = animation;
}

void Assets::addFont(const std::string &name, const std::string &path)
{
    const auto fullPath = getFullPath(path);
    sf::Font font;
    if (!font.loadFromFile(fullPath))
    {
        std::cerr << "Error: Could not load font: " << fullPath << "\n";
        throw std::runtime_error("Failed to load font: " + fullPath);
    }
    m_fontMap[name] = font;
}

void Assets::addSound(const std::string& soundName, const std::string& path)
{
    const auto fullPath = getFullPath(path);
    sf::SoundBuffer sb;
    if (!sb.loadFromFile(fullPath))
    {
        std::cerr << "Could not load sound: " << fullPath << "\n";
        exit(-1);
    }
    m_soundBufferMap[soundName] = sb;
    m_soundMap[soundName] = sf::Sound(m_soundBufferMap.at(soundName));
}

const sf::Texture &Assets::getTexture(const std::string &name) const
{
    if (m_textureMap.find(name) == m_textureMap.end())
    {
        throw std::runtime_error("Texture not found: " + name);
    }
    return m_textureMap.at(name);
}

const Animation &Assets::getAnimation(const std::string &name) const
{
    if (m_animationMap.find(name) == m_animationMap.end())
    {
        throw std::runtime_error("Animation not found: " + name);
    }
    return m_animationMap.at(name);
}

const sf::Font &Assets::getFont(const std::string &name) const
{
    if (m_fontMap.find(name) == m_fontMap.end())
    {
        throw std::runtime_error("Font not found: " + name);
    }
    return m_fontMap.at(name);
}

sf::Sound &Assets::getSound(const std::string& soundName) const
{
    auto it = m_soundMap.find(soundName);
    assert(it != m_soundMap.end());
    return it->second;  // Directly return non-const reference from mutable map
}

const std::map<std::string, sf::Texture>& Assets::getTextures() const
{
    return m_textureMap;
}

const std::map<std::string, Animation>& Assets::getAnimations() const
{
    return m_animationMap;
}

std::map<std::string, sf::Sound>& Assets::getSounds()
{
    return m_soundMap;
}