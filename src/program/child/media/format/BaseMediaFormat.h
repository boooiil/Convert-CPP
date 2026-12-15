#ifndef E138CB9D_900E_4892_AF7D_E17CD1E460D2
#define E138CB9D_900E_4892_AF7D_E17CD1E460D2

#include <set>
#include <string>

class BaseMediaFormat {
public:
  virtual ~BaseMediaFormat() = default;

  BaseMediaFormat(int crf, float bitrate_constant, float bitrate_min,
                  float bitrate_max, int width, int height, int crop_width,
                  int crop_height, int scale_width, int scale_height)
      : crf(crf), bitrate_constant(bitrate_constant), bitrate_min(bitrate_min),
        bitrate_max(bitrate_max), width(width), height(height),
        crop_width(crop_width), crop_height(crop_height),
        scale_width(scale_width), scale_height(scale_height) {}

  virtual auto getName() const -> std::string { return "BaseMediaFormat"; }

  virtual auto getAliases() const -> std::set<std::string> { return {}; };

  auto get_width() const -> int { return width; };
  auto get_height() const -> int { return height; };

  auto get_crop_width() const -> int { return crop_width; };
  auto get_crop_height() const -> int { return crop_height; };

  auto get_scale_width() const -> int { return scale_width; };
  auto get_scale_height() const -> int { return scale_height; };

  auto get_crf() const -> int { return crf; };

  auto get_bitrate_constant() const -> float { return bitrate_constant; };
  auto get_bitrate_min() const -> float { return bitrate_min; };
  auto get_bitrate_max() const -> float { return bitrate_max; };

  auto get_crop_string() const -> std::string {
    return std::to_string(this->get_crop_width()) + ":" +
           std::to_string(get_crop_height());
  }
  auto get_scale_string() const -> std::string {
    return std::to_string(this->get_scale_width()) + ":" +
           std::to_string(get_scale_height());
  }
  auto get_resolution_string() const -> std::string {
    return std::to_string(this->get_width()) + ":" +
           std::to_string(get_height());
  }

private:
  int crf = 0;

  float bitrate_constant = 0.0;
  float bitrate_min = 0.0;
  float bitrate_max = 0.0;

  int width = 0;
  int height = 0;

  int crop_width = 0;
  int crop_height = 0;

  int scale_width = 0;
  int scale_height = 0;
};

#endif /* E138CB9D_900E_4892_AF7D_E17CD1E460D2 */
