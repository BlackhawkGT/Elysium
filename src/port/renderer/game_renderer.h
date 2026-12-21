#pragma once
// Draws the game's shapes with Vulkan, as the PS1's graphics chip draws them. A lot of this will have commentation for
// good reason; the PS1 is very strange to me and making sure I don't forget what it does is important.
//
// Each frame the game draws for the screen is a render target of its own, at a higher resolution than the PS1's, with
// positions in PS1 pixels as the game places its frames and textures. Textures with a palette are read from layers
// of ready colors, which the card makes from the textures the game loaded. Dithering and the mask bit check aren't
// done yet.
#include "renderer/drawing_list.h"
#include "renderer/game_textures.h"
#include "renderer/vulkan_device.h"

#include <array>
#include <cstdint>
#include <functional>
#include <initializer_list>
#include <memory>
#include <mutex>
#include <span>
#include <string>
#include <unordered_map>
#include <vector>

class DrawingThread;

class GameRenderer {
public:
    using Rect = PixelRect;
    using enum renderer::DepthTest;

    GameRenderer() = default;
    GameRenderer(const GameRenderer&) = delete;
    GameRenderer& operator=(const GameRenderer&) = delete;
    ~GameRenderer() { shutdown(); }

    // A 320 x 240 frame's pixels per PS1 pixel, across and down. A wide screen draws narrower, so a larger scale
    // across keeps it sharp.
    bool init(VulkanDevice& device, int scale_x, int scale_y, std::string& error);
    // For a change of Vulkan version while the drawing thread has nothing to do, with what the game drew kept in
    // memory in between
    void leave_device();
    bool enter_device(std::string& error);
    // Compiles the drawing shaders and makes the pipelines once there is a game to draw. Later calls return at
    // once.
    bool make_pipelines(std::string& error);
    void shutdown();
    // Draws at another scale from now on, carrying the frames and copies over; false if the graphics card has no room
    // for it.
    bool set_scale(int scale_x, int scale_y, std::string& error);
    // Draws on `thread` (nullptr for the calling thread). The game's calls return at once, but set_scale and
    // read_back wait.
    void use_thread(DrawingThread* thread) { thread_ = thread; }

    // On another thread it draws from the list itself, which has to stay as it is
    void draw(std::shared_ptr<const renderer::List> list);
    // Draws from a copy on another thread
    void draw(const renderer::List& list);
    // An empty list with the room of one that has been drawn and that nobody else holds any more
    std::shared_ptr<renderer::List> spare_list();
    // The fog table for the smooth fog, 32 palette steps (0-7) of 128 depth units each (a distance / 4), shifted by
    // the map's scale, growing past game_limit until it is complete at far_limit.
    void set_fog(const uint8_t levels[32], int map_shift, int game_limit, int far_limit);
    // The fog's color (red, green, blue, 0-255) and how far toward it each of the 8 steps goes (0-1; step 0 none)
    void set_fog_color(const float color[3], const float strength[8]);
    // The 16-bit pixel last loaded at (x, y), 0 where nothing was, read without waiting for the drawing
    uint16_t uploaded_pixel(int x, int y) const;
    // How far a letter's distances reach to each side of its outline, in parts of the font's size
    static constexpr float kLetterRange = 0.25f;
    // A letter of a text line in the frame's pixels, with each pixel's distance from its outline (a byte each, `width`
    // to a row, 128 on it, 255 and 1 at the range), the pen's start (`top` is negative above the baseline) and
    // advance.
    struct Letter {
        std::vector<uint8_t> distances;
        int width = 0, height = 0;
        float left = 0, top = 0, advance = 0;
    };
    // Makes a letter of the regular (0) or bold (1) font `pixel_size` pixels tall and `stretch` times as wide, in
    // the frame's pixels, `range` pixels to each side; false if there is none.
    using LetterSource = std::function<bool(uint32_t character, int weight, float pixel_size, float stretch,
                                            float range, Letter& letter)>;
    void set_letter_source(LetterSource source);
    // Textures as the PS1 drew them, without perspective and with 15-bit textures read one PS1 texel at a time
    void set_flat_textures(bool flat);
    // Colors cut off to the whole level below, as the PS1 cuts them, not rounded to the nearest
    void set_cut_colors(bool cut);
    // How long the graphics card spends on each kind of work, while timing is on (the drawing report turns it on)
    enum TimedKind {
        kTimed2d,
        kTimed3dSolid,
        kTimed3dSeeThrough,
        kTimedReadCopies,
        kTimedLayers,
        kTimedUploads,
        kTimedCopies,
        kTimedReadBack,
        kTimedWindow,
        kTimedKinds
    };
    struct CardTimes {
        double milliseconds[kTimedKinds] = {};
        int count[kTimedKinds] = {};  // how often each was sent (batches of shapes, copies, uploads)
    };
    bool can_time() const { return timestamp_period_ > 0; }
    void set_timing(bool on);
    // The times of the work finished since the last call
    CardTimes take_times();
    bool timing() const { return timing_; }
    // Counts the window's pass, timed where it is drawn
    void add_window_time(uint64_t ticks);

    // Loads 16-bit pixels at a place, as the game loads its textures and palettes
    void upload(Rect area, const uint16_t* pixels);
    // A frame drawn several times starts each time from what its area held at first, kept by keep_area and put back
    // by restore_area
    void keep_area(Rect area);
    void restore_area();
    // Reads what lies at a place as 16-bit pixels, the textures loaded there without waiting for the card, a drawn
    // texture from the card
    void read_back(Rect area, uint16_t* pixels);
    // Sends what has been drawn so far to the graphics card and waits for it; on the drawing thread when there is one
    void finish();

    // The place of the frame the window shows
    void set_display_area(Rect area);
    Rect display_area() const { return display_; }
    // The shape of the shown area as width / height, 4:3 for the game whatever its pixel size. 0 keeps pixels
    // square.
    void set_display_aspect(float aspect);
    // The parts of a PS1 pixel a narrowed shape's corners lie on, 1 without narrowing
    void set_narrowing(int of);
    float display_aspect() const { return display_aspect_; }
    // While the game has its display off, the window shows black and the frames stay as they are.
    void set_display_enabled(bool enabled);
    bool display_enabled() const { return display_enabled_; }
    // The display's settings as the frame being shown has them, which may be a frame behind the game's
    Rect shown_area() const { return shown_; }
    float shown_aspect() const { return shown_aspect_; }
    bool shown_enabled() const { return shown_enabled_; }
    // Where the shown area is drawn after finish(), in the pixels of the frame it shows, with no size
    // when no frame holds it
    struct ShownFrame {
        VkImage image = VK_NULL_HANDLE;
        VkImageView view = VK_NULL_HANDLE;
        int x = 0, y = 0, width = 0, height = 0;
    };
    ShownFrame shown_frame() const;
    int scale_x() const { return scale_x_; }
    int scale_y() const { return scale_y_; }

private:
    struct Vertex {
        float x, y;
        uint32_t color;    // red, green, blue in the low 3 bytes
        float u, v;
        uint32_t texture;  // texture page settings (low 16 bits) with the layer of a texture that has a palette or
                           // of a 15-bit page's loaded textures (high 16 bits), or a letter's border color
        uint32_t flags;    // kTexturedShape and the others, with a letter's strokes and border or a decal's steps
                           // above them
        float depth = 1;   // for textures and shading in perspective
        float distance = 1;  // for the depth test
        uint32_t table_place = renderer::kNoTablePlace;
        union {
            // Where its texture measures start in the tables, in words, with the top bit set for a rectangle's,
            // which have limits, or where a band's two outlines do
            uint32_t texture_measures = 0;
            // A sprite's corner past its 4096ths of a PS1 pixel, in 65536ths of those, across and down
            uint32_t corner_rest;
            // A narrowed sprite's corner across before the narrowing, in 4096ths of a PS1 pixel
            int32_t own_x;
        };
        // Its number + 1 in a followed run (0 if none), where a surface shape's measures or a shared plane start
        // in the tables, or a narrowed sprite's parts (low byte) of so many (next byte) and the place it narrows
        // toward in half PS1 pixels (high 16 bits)
        uint32_t run_triangle = 0;
        float least_u = 0, least_v = 0, most_u = 0, most_v = 0;
    };
    // Each texture coordinate as (measure[0] + measure[1] * x + measure[2] * y) / measure[3] at a PS1 pixel,
    // wrapped to 32 bits, so a texel border on a pixel's corner takes the right texel
    struct TextureMeasures {
        int32_t across[4] = {};  // measure[3] is 0 where the corners don't allow it
        int32_t down[4] = {};
        // A rectangle's first and last texels (across | down << 16), which a pixel on its edge stays within
        uint32_t first = 0, last = 0xFFFFFFFF;
    };
    // A triangle's measures, for coordinates spread evenly between corners on whole PS1 pixels or their halvings
    static TextureMeasures measure_texture(const Vertex& a, const Vertex& b, const Vertex& c, int narrowing_of);
    // Where the measures are in the tables, written once for shapes that follow each other with the same ones
    uint32_t measures_place(const TextureMeasures& measures);
    // How a batch of shapes is drawn, with its blend (kOpaque and the others) and which of its texels it draws
    struct Batch {
        int blend = 0;
        uint32_t texel_filter = 0;
        int depth_test = kNoDepthTest;
        uint32_t owner = 0;
        bool once = false;
        bool drawing_order = false;
        bool follows_run = false;
        bool behind_3d = false;
        bool on_surface = false;
        bool in_plane = false;
        bool operator==(const Batch&) const = default;
    };
    // Whether the depth image holds floats. How a card rounds a depth to whole numbers is its own.
    bool float_depths() const
    {
        return depth_format_ == VK_FORMAT_D32_SFLOAT_S8_UINT || depth_format_ == VK_FORMAT_D32_SFLOAT;
    }
    // A see-through 3D shape going by the drawing order tests float depths in the shader, as the card would
    bool tests_own_depths(const Batch& batch) const
    {
        return batch.drawing_order && !batch.behind_3d && float_depths();
    }
    // A triangle's area on the screen
    struct Bounds {
        float left, top, right, bottom;
    };
    // An image for a drawing pass, which keeps what the image holds
    static PassImage pass_image(const Image& image)
    {
        return {image.view, image.format, image.width, image.height, image.usage};
    }
    // So many of a render target's pixels to so many PS1 pixels
    struct Scale {
        int pixels = 1, per = 1;
        float value() const { return float(pixels) / float(per); }
        // The same scale in the smallest whole numbers, as the shaders take it
        Scale lowest() const;
        // A corner's place on the 16ths of a pixel the vertex shader's on_grid puts it on for a render target at this
        // scale, in a frame's pixels (`frame_pixels` to a PS1 pixel)
        float on_grid(float place, int frame_pixels) const;
        // The first pixel whose corner isn't before a point `at` 256ths of a PS1 pixel on from the render target's
        // corner
        int edge(int64_t at) const;
        bool operator<(const Scale& other) const { return int64_t(pixels) * other.per < int64_t(other.pixels) * per; }
    };
    // A render target, a frame or a copy, whose pixel (0, 0) is the PS1 pixel at its area's corner
    struct RenderTarget {
        VkImage image = VK_NULL_HANDLE;
        Rect area{};
        Scale scale_x, scale_y;
        VkImageView view = VK_NULL_HANDLE;
        VkDescriptorSet read_set = VK_NULL_HANDLE;  // for a shader to read it, if it has one
        uint32_t image_width = 0, image_height = 0;
        VkImageUsageFlags usage = 0;
        // The same place and scale with another image's pixels
        RenderTarget with(const Image& other, VkDescriptorSet other_read_set = VK_NULL_HANDLE) const
        {
            return {other.image, area, scale_x, scale_y, other.view, other_read_set, other.width, other.height,
                    other.usage};
        }
        // The first of its pixels whose corner isn't before PS1 pixel x, plus `fraction` 256ths of one
        int edge_x(int x, int fraction = 0) const;
        int edge_y(int y, int fraction = 0) const;
        // All of the game's places, laid so the area lands on the render target
        VkViewport viewport() const;
    };
    // An area of one render target and where it goes in another (the same size in PS1 pixels)
    struct Transfer {
        Rect from, to;
    };

    bool make_device_objects(std::string& error);
    void choose_depth_format();
    bool make_buffers_and_images(const VkPhysicalDeviceProperties& properties, std::string& error);
    bool make_descriptor_sets(std::string& error);
    bool make_pipeline_layouts(std::string& error);
    bool make_commands(std::string& error);
    bool make_timing_pools(const VkPhysicalDeviceProperties& properties, std::string& error);
    void start_images();
    void drop_device_objects();
    // Makes an image anew, cleared, unless it has this size already, and gives the new one to `read_set` for shapes
    // to read; false when the card has no room for it
    bool size_image(Image& image, uint32_t width, uint32_t height, VkImageUsageFlags usage,
                    VkFormat format = VK_FORMAT_R8G8B8A8_UNORM, VkDescriptorSet read_set = VK_NULL_HANDLE);
    // Records the start of one of the images, in the general layout and cleared (the depths all far, no places)
    void start_image(const Image& image, bool depths = false, bool places = false);
    // While shapes read the depths, a depth image is held in this layout, where it can't be written
    VkImageLayout depths_read_layout() const
    {
        return has_stencil_ ? VK_IMAGE_LAYOUT_DEPTH_READ_ONLY_STENCIL_ATTACHMENT_OPTIMAL
                            : VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL;
    }
    // Gives the sets drawn with the frames' places and depths to read
    void write_depth_textures();
    // Gives a render target's set its image for shapes to read
    void write_read_set(VkDescriptorSet set, const Image& image);
    VkPipeline* pipelines_for(const Batch& batch, bool plain);
    void push_settings(const Batch& batch, bool decal_steps);
    // The push constants for a batch, up to 32 words
    void fill_settings(const Batch& batch, bool decal_steps, uint32_t* words) const;
    // The pipeline and the depth and stencil settings a draw goes by
    struct DrawState {
        VkPipeline pipeline;
        bool tests_depth;
        VkCompareOp depth_compare;
        bool writes_depth, tests_stencil;
        VkCompareOp stencil_compare;
        uint32_t stencil_compare_mask, stencil_write_mask, stencil_reference;
    };
    DrawState colors_state(const Batch& batch, bool keeps_depth, bool depths_first, bool plain);
    // Gives the commands only what differs from what they have
    void set_state(const DrawState& state);
    // What the commands being recorded have, unknown at their start and after a pipeline with settings of its own
    DrawState state_set_{};
    bool state_known_ = false;

    // The list's calls, in their order
    void play(const renderer::List& list);
    void set_area(Rect area, int trim_left, int trim_right);
    void set_mask(bool set);
    void draw_polygon(const renderer::Shape& shape);
    // A shadow's four corners drawn onto the surfaces under it, through the box with this number
    void draw_onto_surface(const Vertex* corners, int mode, bool textured, uint32_t box, uint32_t left_out);
    void draw_line(const renderer::Shape& shape);
    void draw_sprite(const renderer::Shape& shape);
    void clear(Rect area, uint32_t color);
    void copy(Rect from, int x, int y);
    // Joins a texture to the loaded ones
    void load(Rect area, GameTextures::Colors colors);
    void ripple(Rect frame, uint32_t tint, int amount, bool by_factor, int position);
    // A text line with `count` characters, two to a word, low half first
    void draw_text(const renderer::TextLine& line, uint32_t count, std::span<const uint32_t> characters);
    // Room in the atlas of letters for an image of this size; false when it is full
    bool find_letter_room(int width, int height, int& x, int& y);
    // What a text line's letters are made and placed by, in the pixels of the frame drawn into
    struct TextStyle {
        float scale_x, scale_y, pixel_size, range;
        uint64_t size_key;
        int weight, stretch;
        uint32_t flags, border;
    };
    // False when the line draws nothing
    bool text_style(const renderer::TextLine& line, TextStyle& style) const;
    static uint64_t letter_key(const TextStyle& style, uint32_t character);
    void make_new_letters(const TextStyle& style);
    // Sends the pending copies of letters to the atlas and moves the staging buffer past them
    void send_letter_copies(size_t& pending);
    void upload_new_letters();
    void draw_letters(const renderer::TextLine& line, const TextStyle& style);
    void add_letter_triangle(const Vertex& a, const Vertex& b, const Vertex& c);
    // A band between two outlines, the inner one's corners (x and y as floats) and then the outer one's
    void draw_band(uint32_t color, std::span<const uint32_t> places);
    // What a triangle reads its texels from
    struct TriangleTexture {
        bool with_palette = false, follows = false, reads_strips = false, loaded_alone = false;
        uint32_t layer = 0, kinds = 0;
    };
    // What a triangle's corners get besides what the game gave them
    struct CornerSettings {
        bool narrowed_in_run = false, with_measures = false;
        uint32_t run_triangle = 0, plane = 0, texture_place = 0;
        float least_u = 0, least_v = 0, most_u = 0, most_v = 0;
    };
    static Bounds bounds_of(const Vertex& a, const Vertex& b, const Vertex& c);
    bool skips_triangle(const Vertex& a, const Vertex& b, const Vertex& c, const Bounds& bounds) const;
    size_t cells_in_area(const Bounds& bounds) const;
    TriangleTexture triangle_texture(const Vertex& a, const Vertex& b, const Vertex& c, bool textured,
                                     bool semi_transparent, const Bounds& bounds);
    void read_15_bit_texture(const Vertex& a, const Vertex& b, const Vertex& c, bool semi_transparent,
                             const Bounds& bounds, TriangleTexture& texture);
    // Starts a new batch when the triangle doesn't fit the one being filled
    void choose_batch(const Vertex& a, const Vertex& b, const Vertex& c, const Bounds& bounds, bool semi_transparent,
                      int mode, bool textured, const TriangleTexture& texture);
    // Makes the triangle's texture measures and its place in a run or a shared plane
    CornerSettings corner_settings(const Vertex& a, const Vertex& b, const Vertex& c, bool textured,
                                   bool semi_transparent, int mode, const TriangleTexture& texture);
    void write_corners(const Vertex& a, const Vertex& b, const Vertex& c, bool textured,
                       const TriangleTexture& texture, const CornerSettings& settings);
    void add_triangle(const Vertex& a, const Vertex& b, const Vertex& c, bool semi_transparent, int mode,
                      bool textured);
    // The batch for the shape being drawn, with this blend and texel filter
    Batch batch_for(int blend, uint32_t texel_filter, bool follows_run = false) const;
    bool overlaps_batch(const Vertex& a, const Vertex& b, const Vertex& c, const Bounds& bounds) const;
    void draw_batch_pass(const Batch& batch);

    void begin_commands();
    // The frame that shapes drawn in this area go into, one that holds it all before one it only reaches
    // into, where the rest of it isn't drawn, and of two alike the one named later. -1 when it reaches into none.
    int frame_for(Rect area) const;
    // Sets drawn_frame_, the frame for the drawing area
    void find_drawn_frame();
    int drawn_frame_ = -1;
    // Ends the drawing pass without drawing the batch, for work outside it
    void close_pass();
    // An area of PS1 pixels in a render target's pixels, those whose corners lie in it
    VkRect2D to_pixels(int target, Rect area) const;
    RenderTarget render_target(int number) const;
    // Clears part of an image outside the drawing pass
    void clear_area(const Image& image, VkRect2D rect, const VkClearColorValue& color);
    // Records copies of areas from one render target to another, stretched where their scales differ; the caller adds
    // barriers
    void record_transfers(const RenderTarget& from, const RenderTarget& to, std::span<const Transfer> parts);
    // The game draws its next frame for the screen in `area`
    void use_frame(Rect area, int per_x, int per_y);
    // Copies a part of a frame or a copy to another place, into the frame that lies there or kept as a copy of
    // its own among the textures
    void copy_from_target(int from_target, Rect from, Rect to);
    // Puts a render target's drawn texture on top in an area. A frame it lies over starts anew from what lies there
    // when it is named next, as on the PS1, where both are one memory.
    void drawn_over_frames(Rect area, int target);
    // The copy for an area at a scale, the one kept there before or a spare one
    int keep_copy(Rect area, Scale scale_x, Scale scale_y);
    // Lets go of the copies whose drawn textures lie on top nowhere any more, since nothing can read them
    void drop_hidden_copies();
    uint32_t drawn_swept_ = ~0u;  // the loaded textures' drawn_changes() when it last looked
    // Of the render targets from `first` up to `end`, one that shows nowhere any more, else the one named or made
    // longest ago
    int spare_target(int first, int end) const;
    void begin_drawing();
    void end_drawing();
    // Makes sure the drawing pass covers this area too (clears ignore the drawing area)
    void cover(Rect area);
    void draw_batch();
    void full_barrier();
    void full_barrier(VkCommandBuffer commands);
    // The pixels of its texture page a triangle reads, 16 bits each, or with `and_next` up to the texel after its
    // last each way, which a pixel on its edge can take
    static Rect texels_read(uint32_t texture, const Vertex& a, const Vertex& b, const Vertex& c, bool and_next = false);
    // A triangle with a 15-bit texture reads the frame it is drawn into, from the frame's copy. `followable` when
    // the shape can be part of a run the shader follows back, `blended` when semi-transparent, `cells` the run table
    // cells it takes.
    void read_frame_drawn(uint32_t texture, const Vertex* corners, bool followable, bool blended, size_t cells);
    // Takes the copy of a frame that shapes drawn into it read, unless nothing was drawn into the frame since
    void copy_frame_to_read(int frame);
    // Whether a triangle draws over one of the run drawn since the frame's last copy
    bool draws_over_run(const Vertex* corners) const;
    // The run's table for the shader, for a run with this many triangles
    size_t run_table_words(size_t triangles) const;
    // Adds a triangle to the run the shader follows back, semi-transparent in the given way (-1 for opaque); its
    // number in the run
    uint32_t add_run_triangle(const Vertex& a, const Vertex& b, const Vertex& c, int blend_mode,
                              const TextureMeasures& measures, uint32_t loaded_layer);
    void clear_run();
    // Writes the run's table for the batch about to be drawn
    void write_run_table();

    VulkanDevice* device_ = nullptr;
    int scale_x_ = 1, scale_y_ = 1;
    // The render targets, by the numbers the game's drawn textures name them by. First the frames the game draws
    // for the screen, sharing one set of depths and places (the place in the 3D ordering table of the solid shape
    // showing at each pixel), which are as large as the largest of them. Then the copies, the parts of a frame the
    // game copied among its textures to draw them again, each at its frame's scale, and what an earlier frame left
    // where no later one lies. The game keeps one or two copies at a time, and the spare ones let one stay until
    // its place is loaded over.
    static constexpr int kFrames = 2, kCopies = 4, kTargets = kFrames + kCopies;
    struct OwnTarget {
        Image image;
        Rect area{};
        Scale scale_x, scale_y;
        bool live = false;
        bool overlaid = false;  // a frame over whose area another drawn texture was put since it was named
        uint32_t used = 0;  // when it was last named or made; the one longest ago gives way to a new one
        VkDescriptorSet read_set = VK_NULL_HANDLE;  // for shapes that read it
    };
    OwnTarget targets_[kTargets];
    uint32_t targets_used_ = 0;
    // Makes the images of the live render targets and the frames (those not live at their default scales), and
    // depths and places as large as the largest frame. If one fails, none is kept.
    bool make_target_images(OwnTarget* targets, Image& depth, Image& places, int scale_x, int scale_y,
                            std::string& error);
    // After the render targets were made anew, no frame's copy is left to read and the letters are made again
    void forget_copies_and_letters();
    // An image's pixels (4 bytes each) from the card into memory, or back onto it
    void carry_pixels(const Image& image, std::vector<uint8_t>& pixels, bool onto_card);
    // What leave_device read for enter_device, and whether the pipelines were made
    struct Carried {
        Image* image = nullptr;
        uint32_t width = 0, height = 0;
        std::vector<uint8_t> pixels;
    };
    std::vector<Carried> carried_;
    bool carried_pipelines_ = false;
    // The most pixels a PS1 pixel takes across and down, in lowest terms, at the drawing scale and in the live
    // frames, for the sprites' check
    int most_pixels_x_ = 1, most_pixels_y_ = 1;
    void find_most_pixels();
    Image frame_depth_, frame_places_;
    int target_ = -1;  // the frame the drawing pass draws into
    // A copy of a frame for the shapes drawn into it that read it, since the card can't read the render target it
    // draws into. Made when the first such shape comes.
    Image read_copy_;
    VkDescriptorSet read_copy_set_ = VK_NULL_HANDLE;
    int read_copy_of_ = -1;         // the frame it was taken from
    bool read_copy_fresh_ = false;  // and nothing was drawn into that frame since
    static constexpr int kReadCopy = kTargets;
    // The render target the batch's 15-bit shapes read, a number in targets_ or kReadCopy
    int read_ = 0;
    void read_from(int target);
    // Gives the drawing pass a render target to read, when it isn't the one given already
    void bind_read(int target);
    int bound_read_ = -1;
    Image kept_;  // what keep_area kept of a frame, made when first needed
    Rect kept_area_{};
    VkFormat depth_format_ = VK_FORMAT_UNDEFINED;
    bool has_stencil_ = false;  // the depth image has a stencil, which keeps whose model shows at each pixel
    MappedBuffer staging_;  // pixels on their way in or out
    size_t staging_used_ = 0;
    MappedBuffer vertices_;
    size_t vertices_used_ = 0;
    VkSampler sampler_ = VK_NULL_HANDLE;
    VkDescriptorSetLayout set_layout_ = VK_NULL_HANDLE, read_set_layout_ = VK_NULL_HANDLE;
    VkDescriptorPool descriptor_pool_ = VK_NULL_HANDLE;
    VkDescriptorSet descriptor_set_ = VK_NULL_HANDLE;
    VkPipelineLayout pipeline_layout_ = VK_NULL_HANDLE;
    // By kind of drawing (solid 3D, see-through 3D, behind the 3D, onto a surface, in a shared plane), then by blend,
    // depths only or letters. Sets 7 to 13 are for plain batches, and 14 and 15 for a pass without depths.
    VkPipeline pipelines_[16][7] = {};
    // A run the shader follows back, which blends in the shader, in a pass with depths and without
    VkPipeline run_pipelines_[2] = {};
    VkPipeline wave_pipeline_ = VK_NULL_HANDLE;  // the screen ripple, with the frame as its only target
    // A part of a render target copied smaller into another, its pixels blended by show.frag
    VkPipelineLayout shrink_layout_ = VK_NULL_HANDLE;
    VkPipeline shrink_pipeline_ = VK_NULL_HANDLE;
    VkCommandPool command_pool_ = VK_NULL_HANDLE;
    VkCommandBuffer commands_ = VK_NULL_HANDLE;
    // The commands that make texture layers, which the card carries out before the recording's drawing
    VkCommandBuffer layer_commands_ = VK_NULL_HANDLE;
    bool layers_recorded_ = false;  // some are recorded
    bool layers_timed_ = false;     // and timed, in the set sent
    uint32_t recordings_ = 0;       // how many recordings were begun
    VkFence fence_ = VK_NULL_HANDLE;
    bool recording_ = false;
    // Work is recorded into one of two sets of commands and buffers while the card carries out the other; spare_ is
    // the other.
    struct Recording {
        VkCommandBuffer commands = VK_NULL_HANDLE, layer_commands = VK_NULL_HANDLE;
        bool layers_timed = false;
        VkFence fence = VK_NULL_HANDLE;
        MappedBuffer staging, vertices, tables;
        VkDescriptorSet descriptor_set = VK_NULL_HANDLE;  // the textures and these run tables
        VkDescriptorSet layer_set = VK_NULL_HANDLE;
        VkQueryPool timing_pool = VK_NULL_HANDLE;
        std::vector<uint8_t> timing_kinds;
        bool timing_recorded = false;
        bool sent = false;  // to the graphics card, and not waited for yet
    };
    Recording spare_;
    bool sent_ = false;  // the set being recorded was sent and not waited for yet
    void swap_recordings();
    void wait_for_sent();
    // Sends what is recorded and waits until the graphics card has done it, keeping the same set (for reading back)
    void finish_and_wait();
    // Waits until the graphics card has done everything sent, in both sets
    void wait_idle();
    // A drawing pass covers only the drawing area it starts with (and what cover() adds), since phones' chips load
    // and store what it covers
    Rect pass_area_{};
    Rect pass_extra_{};
    // The 3D's area, while begin_3d starts the pass that covers just it and clears its depths and places
    Rect pass_clears_3d_{};
    // The area of the 3D coming later in the frame's list, cleared by the frame's first pass so what comes before
    // the 3D shares that pass
    Rect coming_3d_{};
    int coming_3d_frame_ = -1;
    bool coming_3d_cleared_ = false;
    // The coming 3D keeps its places, so the frame's passes have them from its start
    bool places_from_start_ = false;
    bool pass_has_places_ = false;
    // Looks ahead in the list from a frame's start for its 3D
    void expect_3d(renderer::List::Reader ahead, Rect frame);
    // Ends the drawing so the places, last read as a texture, can be drawn into
    void ready_places();
    // The color a clear gives the pass that starts for it, when the pass covers just the cleared part
    const VkClearColorValue* pass_clear_ = nullptr;
    // For the timing, a timestamp wherever the kind of work changes, read when the work has finished
    void mark_time(TimedKind kind);
    void read_times();
    static constexpr uint32_t kTimingMarks = 4096;
    VkQueryPool timing_pool_ = VK_NULL_HANDLE;
    double timestamp_period_ = 0;        // nanoseconds a tick; 0 when the card can't time its work
    bool timing_ = false;
    bool timing_recorded_ = false;       // the commands being recorded are timed
    std::vector<uint8_t> timing_kinds_;  // the kind of work after each timestamp
    CardTimes times_;
    // times_ as of the last finish(), for take_times from another thread
    std::mutex finished_times_mutex_;
    CardTimes finished_times_;
    bool drawing_ = false;
    bool solid_part_ = false;  // from the 3D's start to its see-through part
    bool keeps_places_ = true;  // for see-through 3D going by the drawing order and what lies behind the 3D
    // After the solid part its depths are only read, so shapes can read them as a texture while they are tested
    // against. A pass begins with the depth image in the layout that fits.
    bool reading_depths_ = false;
    bool pass_reads_depths_ = false;
    // A frame's passes come without the depth image until its 3D begins or is seen coming, so a frame without 3D
    // never loads it
    bool has_depths_ = false;
    bool pass_has_depths_ = false;
    bool depths_read_only_ = false;  // the frames' depth image is held in the layout for reading
    uint32_t table_place_ = renderer::kNoTablePlace;
    bool behind_3d_ = false;
    bool solid_paused_ = false;  // the solid part paused for what is drawn behind it

    // The drawing area, its sides inside, with the parts of a PS1 pixel left out at its left and right in 256ths
    int area_left_ = 0, area_top_ = 0, area_right_ = 1023, area_bottom_ = 511;
    int area_trim_left_ = 0, area_trim_right_ = 0;
    Rect drawing_area() const
    {
        return {area_left_, area_top_, area_right_ - area_left_ + 1, area_bottom_ - area_top_ + 1};
    }
    bool set_mask_ = false;
    // Each scrolled strip as the shader takes it, its place (x | y << 16), its size (width | height << 10, with a
    // strip whose rows go round its first row << 20 and the top bit) and the window's place (x | y << 16, y in 64ths
    // of a row)
    uint32_t texture_scrolls_[3 * renderer::kScrolledStrips] = {};
    // Where each one's longer strip lies, as the shader takes it
    uint32_t strip_layers_[renderer::kScrolledStrips] = {};
    bool rectangle_ = false;    // the shape being drawn is a stretched rectangle
    int narrowing_of_ = 1;
    TextureMeasures last_measures_;
    uint32_t last_measures_place_ = UINT32_MAX;  // none in this recording's tables yet
    // The shape being drawn isn't on the game's whole pixels, so the PS1's size limit doesn't apply
    bool any_size_ = false;
    int depth_test_ = kNoDepthTest;  // the settings of the shape being drawn, from here down
    uint32_t owner_ = 0;
    bool once_ = false;
    bool drawing_order_ = false;
    bool on_surface_ = false;
    uint32_t surface_measures_ = 0;  // where the shape's measures start in the tables, in words
    // A surface's box with the solid triangles that cross it
    struct SurfaceBox {
        renderer::Surface surface;
        float rows[12];   // turn a point into how far along each side it lies, 0 to 1 inside
        float left, top;  // its middle on the screen
        Bounds bounds;    // its area on the screen
        // Each one's corners across and down, then its depth at the box's corner and how it rises across and down
        std::vector<float> triangles;
        float farthest;     // how far across or down, either way, their farthest corner lies
        float least, most;  // how far down the reach the triangles it can land on lie
    };
    std::vector<SurfaceBox> surface_boxes_;
    size_t surface_count_ = 0;  // the boxes of the 3D begun
    Bounds surfaces_bounds_{};  // the area on the screen of them all
    // The boxes of List::surfaces, a renderer::Surface in each 20 words
    void set_surfaces(std::span<const uint32_t> words);
    void begin_3d(Rect area, bool keeps_places);
    void see_through_part();
    void behind_3d(bool behind);
    void set_scrolled_strip(int number, const renderer::ScrolledStrip& strip);
    void keep_for_surfaces(const Vertex& a, const Vertex& b, const Vertex& c, const Bounds& bounds);
    // A plane as the shader reads it, a point on the screen with its depth there (1 / distance) and how the depth
    // changes across and down. `place` is one past where it lies in the tables, in words, 0 until the recording has
    // it.
    struct SharedPlane {
        float x, y, across, down, depth;
        uint32_t place;
        double area;  // of the triangle it is made from, 0 until there is one
    };
    std::vector<SharedPlane> shared_planes_;  // by number, since the 3D began
    uint32_t shared_plane_ = 0;               // the number for the triangle being drawn, 0 for none
    // Takes each shared plane's depths from its largest triangle in the rest of the list's 3D, so a sliver's rounding
    // doesn't tilt it
    void make_shared_planes(renderer::List::Reader ahead);
    // The shared plane of the triangle being drawn, null for none
    SharedPlane* triangle_plane();
    // Where the shared plane of the triangle being drawn lies in the tables
    uint32_t shared_plane_place();
    uint32_t fog_levels_[4] = {};  // the area's fog table, 4 bits a step
    uint32_t fog_map_shift_ = 0;
    uint32_t fog_game_limit_ = 0, fog_far_limit_ = 0;
    uint32_t fog_color_ = 0;         // red, green, blue in the low 3 bytes
    uint32_t fog_strengths_[2] = {}; // a byte a step
    // The loaded textures in drawing order, and as the game's thread loaded them, so it reads them without waiting
    GameTextures textures_, game_thread_textures_;
    // An area's colors from textures_, going on from the left edge of the game's places past their right one, and
    // optionally what the game drew on top
    void read_area(Rect area, uint32_t* colors, bool with_drawn = false);
    // What lies on top in an area inside the game's places, a drawn texture's pixels from the card
    void read_on_top(const Rect& area, uint32_t* colors);
    // A texture page's texel numbers on the card, a layer for each page at 4 bits a texel and then at 8
    struct PageNumbers {
        bool stale = true;
        bool used[256] = {};  // the numbers its texels hold
    };
    PageNumbers numbers_[64];
    Image numbers_image_;
    // A texture page with a palette as ready colors, one layer of the layered image
    struct Layer {
        uint32_t texture = ~0u;  // the page, the color depth and the palette's place, as a corner's texture has them
        bool stale = true;
        uint32_t kinds = 0;  // whether its texels hold solid, see-through and clear colors
        // The part of its page a drawn texture lies over and whether one lies over its palette, as of
        // that count of the loaded textures' drawn_changes()
        Rect under_drawn{};
        bool palette_under_drawn = false;
        uint32_t drawn_seen = ~0u;
        // Made from what the game drew over its texels or its palette, as of that count of drawn_changes()
        bool from_drawn = false;
        uint32_t drawn_made = 0;
        uint64_t used = 0;  // when a shape last asked for it, in layer_asks_
        uint32_t drawn = 0;  // the recording whose shapes last read it, in recordings_
    };
    static constexpr uint32_t kLayers = 256;
    std::vector<Layer> layers_ = std::vector<Layer>(kLayers);
    Image layers_image_;
    std::unordered_map<uint32_t, uint32_t> layer_of_;  // by texture
    uint8_t recent_layers_[256] = {};                  // by a few bits made of the texture
    uint64_t layer_asks_ = 0;
    VkDescriptorSetLayout layer_set_layout_ = VK_NULL_HANDLE;
    VkDescriptorSet layer_set_ = VK_NULL_HANDLE;  // the numbers, the layers and this recording's tables
    VkPipelineLayout layer_layout_ = VK_NULL_HANDLE;
    VkPipeline layer_pipeline_ = VK_NULL_HANDLE;
    // The up to date layer for a texture with a palette, made first when it is new or its texels or colors changed.
    // `from_drawn` for a shape that reads where the game drew.
    uint32_t texture_layer(uint32_t texture, bool from_drawn = false);
    // A texture's layer as it is, a new one when it has none
    uint32_t find_layer(uint32_t texture);
    // A layer for a texture that has none
    uint32_t new_layer(uint32_t key);
    // Whether a drawn texture lies over the texels a triangle reads or over its palette, where the PS1 reads what
    // was drawn
    bool reads_drawn(uint32_t texture, const Vertex& a, const Vertex& b, const Vertex& c);
    std::vector<uint32_t> drawn_layers_;  // the layers made from what the game drew, stale once it draws there again
    void forget_drawn_layer(uint32_t layer);
    void make_layer(uint32_t layer, bool from_drawn);
    // Called after a texture was loaded or copied to `area`, with the part where a color changed
    void loaded(const Rect& area, const Rect& changed);
    // Sets where the longer strips lie that this texture's shapes read between frames; false when it reads none
    bool use_longer_strips(uint32_t texture);
    // Something was drawn into an area of a render target, whose drawn texture lies on top there from now on.
    // `drawn_cover_` is an area of the frame drawn into where it is known to lie on top all over.
    void drew_into(int target, const Rect& drawn);
    Rect drawn_cover_{};
    bool flat_textures_ = false;
    bool cut_colors_ = false;
    // Takes down what make_pipelines made, so it can make them again
    void destroy_pipelines();

    // The batch's corners, written straight into the vertex buffer after what is drawn already
    size_t batch_vertex_count_ = 0;
    std::vector<Bounds> batch_bounds_;                   // each of its triangles'
    std::vector<std::array<float, 6>> batch_triangles_;  // in a batch drawn in two passes, each triangle's corners
    Batch batch_;
    // No shape of the batch uses a scrolled strip, measured texels, a 15-bit texture or letters
    bool batch_plain_ = true;
    // A shape of the batch is a decal, so the batch's depths are drawn before its colors
    bool batch_has_decal_ = false;
    // A batch of see-through textured shapes is drawn twice, first its opaque texels, then the see-through ones
    // with these
    Batch second_pass_;
    bool two_passes_ = false;
    // The last textured shapes read the frame they are drawn into, and what they drew since its last copy
    bool frame_read_run_ = false;
    std::vector<std::array<float, 6>> run_triangles_;
    // A run of 15-bit shapes that read the frame they draw into is drawn in one go. For each pixel the shader
    // follows the texel it reads back through the run's triangles, from a table sorted into cells of 8 x 8 PS1
    // pixels. In a run that blends no triangle draws over another (draws_over_run).
    struct RunTriangle {
        float x[3], y[3];  // in PS1 pixels times the scale, clockwise on the screen
        float u[3], v[3];
        TextureMeasures measures;
        uint32_t page;     // its page's corner and the layer of its loaded textures
        uint32_t own_edges;  // bit n set when the edge from corner n to the next draws the pixels lying on it
        uint32_t shading;  // its color, then kShadingAsItIs and the others
        int cells[4];      // left, top, right, bottom cells it can draw in; right < left for none
    };
    bool follows_run_ = false;  // the shader follows the run so far back
    bool run_blends_ = false;   // and some shape of it is semi-transparent
    std::vector<RunTriangle> run_shapes_;
    Rect run_clip_{};            // the drawing area the run draws in
    int run_cells_[4] = {};      // all of its triangles' cells
    size_t run_cell_total_ = 0;  // how many cells all of them take in all
    std::vector<uint32_t> run_scratch_, run_cursor_;
    // The tables the shaders read, a run's and the measures of shapes drawn onto a surface
    MappedBuffer tables_;
    size_t tables_used_ = 0;
    uint32_t run_table_ = 0;     // where the table of the batch being drawn starts, in words
    bool scissor_changed_ = true;
    std::vector<VkImageCopy> transfer_copies_;
    std::vector<VkImageBlit> transfer_blits_;
    Rect display_{0, 0, renderer::kFrameWidth, renderer::kFrameHeight};
    float display_aspect_ = 0;
    bool display_enabled_ = true;
    Rect shown_{0, 0, renderer::kFrameWidth, renderer::kFrameHeight};
    float shown_aspect_ = 0;
    bool shown_enabled_ = true;
    DrawingThread* thread_ = nullptr;
    // Called from outside the drawing thread while there is one
    bool elsewhere() const;
    template <typename Value>
    void set_display(Value& wanted, Value& shown, Value value);
    // The lists spare_list gave out. The drawing thread lets go of one under the mutex.
    std::mutex lists_mutex_;
    std::vector<std::shared_ptr<renderer::List>> lists_;

    // The atlas of letters that text lines draw from, filled row by row as letters are first drawn, and started over
    // when full
    Image letters_;
    int letters_size_ = 0;
    LetterSource letter_source_;
    struct PlacedLetter {
        float u0 = 0, v0 = 0, u1 = 0, v1 = 0;  // where it is in the atlas, 0-1
        int width = 0, height = 0;             // in pixels; 0 for a letter without an image (a space)
        float left = 0, top = 0, advance = 0;
    };
    // By character << 40 | weight << 39 | size in 16ths of a pixel << 16 | stretch in 256ths
    std::unordered_map<uint64_t, PlacedLetter> placed_letters_;
    int letters_x_ = 0, letters_y_ = 0, letters_row_height_ = 0;
    // Cleared before the next letters go in, since a letter's edge pixels are shaded partly from the texel beside it
    bool letters_to_clear_ = false;
    void start_letters_over();
    // A line's letters that aren't in the atlas yet
    struct NewLetter {
        uint64_t key = 0;
        Letter letter;
        int x = 0, y = 0;
    };
    std::vector<NewLetter> new_letters_;
    std::vector<uint32_t> text_characters_;
    std::vector<VkBufferImageCopy> letter_copies_;
    std::vector<VkBufferImageCopy> read_regions_;
    std::vector<int> on_top_;
};
