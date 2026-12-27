//! SVG to premultiplied RGBA8 pixels, for runtime/ge/hdtex.cpp through the C function below.
use resvg::tiny_skia::{PixmapMut, Transform};
use resvg::usvg::{ImageHrefResolver, Options, Tree};

/// A drawing holds all it shows: a link to another file is left out, never opened.
pub fn parse(svg: &[u8]) -> Result<Tree, String> {
    let options = Options {
        image_href_resolver: ImageHrefResolver {
            resolve_data: ImageHrefResolver::default_data_resolver(),
            resolve_string: Box::new(|_, _| None),
        },
        ..Options::default()
    };
    Tree::from_data(svg, &options).map_err(|e| e.to_string())
}

/// Draws the whole picture over `width` x `height` pixels. `out` is cleared first.
pub fn draw(tree: &Tree, width: u32, height: u32, out: &mut [u8]) -> Option<()> {
    let mut pixels = PixmapMut::from_bytes(out, width, height)?;
    pixels.fill(resvg::tiny_skia::Color::TRANSPARENT);
    let size = tree.size();
    let scale = Transform::from_scale(width as f32 / size.width(), height as f32 / size.height());
    resvg::render(tree, scale, &mut pixels);
    Some(())
}

/// Bytes of a picture and its mip levels: each half the one before, rounded down, to 1x1.
fn levels(width: u32, height: u32) -> impl Iterator<Item = (u32, u32)> {
    let count = 32 - width.max(height).leading_zeros();
    (0..count).map(move |i| ((width >> i).max(1), (height >> i).max(1)))
}

/// Draws an SVG at `width` x `height` and every mip level below it, one after the other, into `out`.
/// Each level is drawn from the SVG, not shrunk from the one above. False when it cannot be drawn.
///
/// # Safety
/// `svg` points to `svg_len` bytes, `out` to `out_len`.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn gt_hdart_draw(
    svg: *const u8,
    svg_len: usize,
    width: u32,
    height: u32,
    out: *mut u8,
    out_len: usize,
) -> bool {
    if svg.is_null() || out.is_null() || width == 0 || height == 0 {
        return false;
    }
    let (svg, out) =
        unsafe { (std::slice::from_raw_parts(svg, svg_len), std::slice::from_raw_parts_mut(out, out_len)) };
    std::panic::catch_unwind(std::panic::AssertUnwindSafe(|| {
        let mut rest = out;
        let Ok(tree) = parse(svg) else { return false };
        for (w, h) in levels(width, height) {
            let Some((level, after)) = rest.split_at_mut_checked(w as usize * h as usize * 4) else { return false };
            if draw(&tree, w, h, level).is_none() {
                return false;
            }
            rest = after;
        }
        true
    }))
    .unwrap_or(false)
}

#[cfg(test)]
mod tests {
    use super::*;

    /// third_party/resvg blurs wide shadows on a smaller copy: they must keep their place, weight and width.
    #[test]
    fn a_blur_stays_where_it_is() {
        let svg = |sigma: f32| {
            format!(r##"<svg xmlns="http://www.w3.org/2000/svg" width="200" height="120"><filter id="f" filterUnits="userSpaceOnUse" x="0" y="0" width="200" height="120"><feGaussianBlur stdDeviation="{sigma}"/></filter><rect x="80" y="40" width="40" height="40" filter="url(#f)"/></svg>"##)
        };
        for sigma in [1.5, 3.0, 4.5, 7.0, 10.0] {
            let mut out = vec![0; 200 * 120 * 4];
            draw(&parse(svg(sigma).as_bytes()).unwrap(), 200, 120, &mut out).unwrap();
            let alpha = |x: usize, y: usize| f64::from(out[(y * 200 + x) * 4 + 3]) / 255.0;
            let (mut weight, mut mean, mut spread) = (0.0, [0.0; 2], 0.0);
            for (x, y) in (0..120).flat_map(|y| (0..200).map(move |x| (x, y))) {
                let a = alpha(x, y);
                weight += a;
                mean[0] += a * (x as f64 + 0.5);
                mean[1] += a * (y as f64 + 0.5);
                spread += a * (x as f64 + 0.5 - 100.0).powi(2);
            }
            assert!((weight / 1600.0 - 1.0).abs() < 0.02, "{sigma}: weight {weight}");
            assert!((mean[0] / weight - 100.0).abs() < 0.05 && (mean[1] / weight - 60.0).abs() < 0.05, "{sigma}: {mean:?}");
            let expected = (1600.0 / 12.0 + f64::from(sigma * sigma)).sqrt();
            assert!(((spread / weight).sqrt() / expected - 1.0).abs() < 0.03, "{sigma}: {}", (spread / weight).sqrt());
        }
    }

    #[test]
    fn every_level_covers_the_whole_picture() {
        // Left half red, right half clear; 6x3 has the levels 3x1 and 1x1.
        let svg = br##"<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 2 1" width="2" height="1"><rect width="1" height="1" fill="#f00"/></svg>"##;
        let mut out = vec![9u8; (6 * 3 + 3 + 1) * 4];
        assert!(unsafe { gt_hdart_draw(svg.as_ptr(), svg.len(), 6, 3, out.as_mut_ptr(), out.len()) });
        assert_eq!(out[..12], [255, 0, 0, 255].repeat(3));
        assert_eq!(out[12..24], [0; 12]);
        assert_eq!(out[72..76], [255, 0, 0, 255]);
        assert_eq!(out[80..84], [0; 4]);
        assert!((127..=128).contains(&out[84]) && out[84] == out[87], "half covered, premultiplied");
        assert!(!unsafe { gt_hdart_draw(svg.as_ptr(), svg.len(), 6, 3, out.as_mut_ptr(), out.len() - 1) });
        assert!(!unsafe { gt_hdart_draw(b"<svg".as_ptr(), 4, 6, 3, out.as_mut_ptr(), out.len()) });
    }
}
