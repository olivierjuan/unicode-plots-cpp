function isosurface(
        x::AbstractVector,
        y::AbstractVector,
        z::AbstractVector,
        V::Union{Function, AbstractArray};
        canvas::Type = BrailleCanvas,
        kw...,
    )
    pkw, okw = split_plot_kw(kw)
    V isa Function && (V = V.(x, y', reshape(z, 1, 1, length(z))))
    plot = Plot(
        map(collect ∘ extrema, (x, y, z))...,
        canvas;
        projection = KEYWORDS.projection,
        labels = false,
        pkw...,
    )
    return isosurface!(plot, x, y, z, V; okw...)
end
@doc (@doc isosurface) function isosurface!(
        plot::Plot{<:Canvas},
        x::AbstractVector,
        y::AbstractVector,
        z::AbstractVector,
        V::AbstractArray;
        color::UserColorType = KEYWORDS.color,
        isovalue::Number = 0,
        centroid::Bool = true,
        legacy::Bool = false,
        cull::Bool = false,
    )
    F = float(promote_type(eltype(x), eltype(y), eltype(z), eltype(V)))
    mc = MarchingCubes.MC(V, Int; x = collect(F, x), y = collect(F, y), z = collect(F, z))
    if legacy
        MarchingCubes.march_legacy(mc, isovalue)
    else
        MarchingCubes.march(mc, isovalue)
    end
    ntri = length(mc.triangles)
    npts = centroid ? ntri : 3ntri
    X, Y, Z = map(_ -> sizehint!(F[], npts), 1:3)
    C = sizehint!(ColorType[], npts)
    color = ansi_color(color ≡ :auto ? next_color!(plot) : color)
    @inbounds for (i1, i2, i3) in mc.triangles
        (i1 ≤ 0 || i2 ≤ 0 || i3 ≤ 0) && continue  # invalid triangle
        back_face = (
            dot(mc.normals[i1], plot.projection.view_dir) < 0 &&
                dot(mc.normals[i2], plot.projection.view_dir) < 0 &&
                dot(mc.normals[i3], plot.projection.view_dir) < 0
        )
        (cull && back_face) && continue
        v1 = mc.vertices[i1]
        v2 = mc.vertices[i2]
        v3 = mc.vertices[i3]
        vc = back_face ? complement(color) : color
        if centroid
            push!(X, (v1[1] + v2[1] + v3[1]) / 3)
            push!(Y, (v1[2] + v2[2] + v3[2]) / 3)
            push!(Z, (v1[3] + v2[3] + v3[3]) / 3)
            push!(C, vc)
        else
            push!(X, v1[1], v2[1], v3[1])
            push!(Y, v1[2], v2[2], v3[2])
            push!(Z, v1[3], v2[3], v3[3])
            push!(C, vc, vc, vc)
        end
    end
    return points!(plot, X, Y, Z, C, falses(length(X)))
end