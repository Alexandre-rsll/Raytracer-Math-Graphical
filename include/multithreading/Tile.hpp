/*
** EPITECH PROJECT, 2026
** G-OOP-400-PAR-4-1-raytracer-9
** File description:
** Tile
*/

#pragma once

struct Tile {
    int x, y;
    int width, height;
    int imageWidth, imageHeight;

    int cost() const { return width * height; }
};
